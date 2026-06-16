#include "Trie.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

Trie::Trie() : root(new TrieNode()) {}
Trie::~Trie() { delete root; }

void Trie::insert(const std::string& word, int freq) {
    TrieNode* curr = root;
    for (char ch : word) {
        if (!curr->children.count(ch))
            curr->children[ch] = new TrieNode();
        curr = curr->children[ch];
    }
    curr->isEndOfWord = true;
    curr->frequency += freq;
}

bool Trie::search(const std::string& word) const {
    TrieNode* node = findNode(word);
    return node && node->isEndOfWord;
}

bool Trie::startsWith(const std::string& prefix) const {
    return findNode(prefix) != nullptr;
}

TrieNode* Trie::findNode(const std::string& prefix) const {
    TrieNode* curr = root;
    for (char ch : prefix) {
        if (!curr->children.count(ch)) return nullptr;
        curr = curr->children[ch];
    }
    return curr;
}

void Trie::dfs(TrieNode* node, std::string current,
               std::vector<std::pair<std::string, int>>& results) const {
    if (!node) return;
    if (node->isEndOfWord)
        results.push_back({current, node->frequency});
    for (auto& [ch, child] : node->children)
        dfs(child, current + ch, results);
}

std::vector<std::pair<std::string, int>> Trie::autocomplete(
    const std::string& prefix, int topK) const {

    std::vector<std::pair<std::string, int>> results;
    TrieNode* node = findNode(prefix);
    if (!node) return results;

    dfs(node, prefix, results);

    std::sort(results.begin(), results.end(),
        [](const auto& a, const auto& b) {
            return a.second != b.second ? a.second > b.second : a.first < b.first;
        });

    if ((int)results.size() > topK)
        results.resize(topK);

    return results;
}

void Trie::loadFromFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open())
        throw std::runtime_error("Cannot open file: " + filepath);

    std::string word;
    int freq;
    while (file >> word >> freq)
        insert(word, freq);
}
