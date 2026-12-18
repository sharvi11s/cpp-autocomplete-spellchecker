#include "../include/TrieEngine.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    TrieEngine engine;
    const std::string dictPath = "data/dictionary.txt";

    std::cout << "Loading dictionary from " << dictPath << "...\n";
    auto loadStart = std::chrono::high_resolution_clock::now();

    if (!engine.loadDictionary(dictPath)) {
        std::cerr << "Error: Could not open " << dictPath << ". Run from the project root folder.\n";
        return 1;
    }

    auto loadEnd = std::chrono::high_resolution_clock::now();
    double loadMs = std::chrono::duration<double, std::milli>(loadEnd - loadStart).count();

    std::cout << "Loaded " << engine.getDictionarySize() << " words in "
              << std::fixed << std::setprecision(2) << loadMs << " ms.\n";
    std::cout << "=========================================================\n";
    std::cout << "Type a prefix to autocomplete (or ':q' to quit):\n";

    std::string query;
    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, query) || query == ":q") {
            break;
        }
        if (query.empty()) continue;

        auto start = std::chrono::high_resolution_clock::now();
        std::vector<std::string> suggestions = engine.getAutocomplete(query, 5);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

        if (!suggestions.empty()) {
            std::cout << "Autocomplete suggestions (" << std::fixed << std::setprecision(3)
                      << elapsedMs << " ms):\n";
            for (size_t i = 0; i < suggestions.size(); ++i) {
                std::cout << "  " << (i + 1) << ". " << suggestions[i] << "\n";
            }
        } else {
            auto spellStart = std::chrono::high_resolution_clock::now();
            std::vector<std::string> corrections = engine.getSpellSuggestions(query, 3);
            auto spellEnd = std::chrono::high_resolution_clock::now();
            double spellMs = std::chrono::duration<double, std::milli>(spellEnd - spellStart).count();

            if (!corrections.empty()) {
                std::cout << "No exact prefix match. Did you mean (" << std::fixed
                          << std::setprecision(3) << spellMs << " ms):\n";
                for (size_t i = 0; i < corrections.size(); ++i) {
                    std::cout << "  * " << corrections[i] << "\n";
                }
            } else {
                std::cout << "No matching words or close spellings found.\n";
            }
        }
    }

    std::cout << "Exiting...\n";
    return 0;
}
