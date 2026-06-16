#pragma once
#include <string>
#include <vector>
#include <unordered_map>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEndOfWord = false;
    int frequency = 0;

    ~TrieNode() {
        for (auto& [ch, node] : children)
            delete node;
    }
};

class Trie {
public:
    Trie();
    ~Trie();

    void insert(const std::string& word, int freq = 1);
    bool search(const std::string& word) const;
    bool startsWith(const std::string& prefix) const;
    std::vector<std::pair<std::string, int>> autocomplete(const std::string& prefix, int topK = 5) const;
    void loadFromFile(const std::string& filepath);

private:
    TrieNode* root;
    TrieNode* findNode(const std::string& prefix) const;
    void dfs(TrieNode* node, std::string current,
             std::vector<std::pair<std::string, int>>& results) const;
};
