#include "../include/TrieEngine.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>

TrieEngine::TrieEngine() : root(std::make_unique<TrieNode>()) {}

std::string TrieEngine::toLowerCase(const std::string& str) const {
    std::string lowerStr = str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return lowerStr;
}

void TrieEngine::insert(const std::string& word, int frequency) {
    std::string cleanWord = toLowerCase(word);
    if (cleanWord.empty()) return;

    TrieNode* current = root.get();
    for (char ch : cleanWord) {
        if (current->children.find(ch) == current->children.end()) {
            current->children[ch] = std::make_unique<TrieNode>();
        }
        current = current->children[ch].get();
    }

    if (!current->isEndOfWord) {
        allWords.emplace_back(cleanWord, frequency);
    }
    current->isEndOfWord = true;
    current->frequency = frequency;
}

bool TrieEngine::loadDictionary(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string word;
        int frequency = 1;

        if (iss >> word) {
            if (!(iss >> frequency)) {
                frequency = 1;
            }
            insert(word, frequency);
        }
    }
    return true;
}

void TrieEngine::collectWords(TrieNode* node, std::string& currentPrefix,
                              std::vector<std::pair<int, std::string>>& matches) const {
    if (!node) return;

    if (node->isEndOfWord) {
        matches.emplace_back(node->frequency, currentPrefix);
    }

    for (const auto& pair : node->children) {
        currentPrefix.push_back(pair.first);
        collectWords(pair.second.get(), currentPrefix, matches);
        currentPrefix.pop_back();
    }
}

std::vector<std::string> TrieEngine::getAutocomplete(const std::string& prefix, int k) const {
    std::string cleanPrefix = toLowerCase(prefix);
    TrieNode* current = root.get();

    for (char ch : cleanPrefix) {
        auto it = current->children.find(ch);
        if (it == current->children.end()) {
            return {};
        }
        current = it->second.get();
    }

    std::vector<std::pair<int, std::string>> matches;
    std::string tempPrefix = cleanPrefix;
    collectWords(current, tempPrefix, matches);

    using FreqWord = std::pair<int, std::string>;
    std::priority_queue<FreqWord, std::vector<FreqWord>, std::greater<FreqWord>> minHeap;

    for (const auto& match : matches) {
        minHeap.push(match);
        if (static_cast<int>(minHeap.size()) > k) {
            minHeap.pop();
        }
    }

    std::vector<std::string> results;
    while (!minHeap.empty()) {
        results.push_back(minHeap.top().second);
        minHeap.pop();
    }
    std::reverse(results.begin(), results.end());
    return results;
}

int TrieEngine::computeEditDistance(const std::string& word1, const std::string& word2) const {
    int m = static_cast<int>(word1.size());
    int n = static_cast<int>(word2.size());

    if (std::abs(m - n) > 2) return 3;

    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (word1[i - 1] == word2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + std::min({
                    dp[i - 1][j],
                    dp[i][j - 1],
                    dp[i - 1][j - 1]
                });
            }
        }
    }
    return dp[m][n];
}

std::vector<std::string> TrieEngine::getSpellSuggestions(const std::string& word, int k) const {
    std::string cleanWord = toLowerCase(word);

    struct Candidate {
        int dist;
        int freq;
        std::string word;
        bool operator<(const Candidate& other) const {
            if (dist != other.dist) return dist < other.dist;
            return freq > other.freq;
        }
    };

    std::vector<Candidate> candidates;
    for (const auto& entry : allWords) {
        int dist = computeEditDistance(cleanWord, entry.first);
        if (dist <= 2) {
            candidates.push_back({dist, entry.second, entry.first});
        }
    }

    std::sort(candidates.begin(), candidates.end());

    std::vector<std::string> results;
    for (int i = 0; i < std::min(k, static_cast<int>(candidates.size())); ++i) {
        results.push_back(candidates[i].word);
    }
    return results;
}

size_t TrieEngine::getDictionarySize() const {
    return allWords.size();
}
