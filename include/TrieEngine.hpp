#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct TrieNode {
    std::unordered_map<char, std::unique_ptr<TrieNode>> children;
    bool isEndOfWord = false;
    int frequency = 0;
};

class TrieEngine {
private:
    std::unique_ptr<TrieNode> root;
    std::vector<std::pair<std::string, int>> allWords;

    std::string toLowerCase(const std::string& str) const;
    void collectWords(TrieNode* node, std::string& currentPrefix,
                      std::vector<std::pair<int, std::string>>& matches) const;
    int computeEditDistance(const std::string& word1, const std::string& word2) const;

public:
    TrieEngine();
    void insert(const std::string& word, int frequency = 1);
    bool loadDictionary(const std::string& filepath);
    std::vector<std::string> getAutocomplete(const std::string& prefix, int k = 5) const;
    std::vector<std::string> getSpellSuggestions(const std::string& word, int k = 3) const;
    size_t getDictionarySize() const;
};
