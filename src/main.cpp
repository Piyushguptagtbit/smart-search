#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include "Trie.h"
#include "AISuggester.h"

void printBanner() {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════╗\n";
    std::cout << "  ║     Smart Search Engine (C++ + AI)   ║\n";
    std::cout << "  ║  Trie autocomplete + Claude AI boost  ║\n";
    std::cout << "  ╚══════════════════════════════════════╝\n\n";
}

void printSuggestions(const std::string& prefix,
                      const std::vector<std::pair<std::string,int>>& trieResults,
                      const std::vector<std::string>& aiResults)
{
    std::cout << "\n── Trie suggestions for \"" << prefix << "\" ──\n";
    if (trieResults.empty()) {
        std::cout << "  (no local matches)\n";
    } else {
        for (auto& [word, freq] : trieResults)
            std::cout << "  • " << word << "  [freq: " << freq << "]\n";
    }

    std::cout << "\n── AI-powered suggestions ──\n";
    if (aiResults.empty()) {
        std::cout << "  (no AI suggestions)\n";
    } else {
        for (auto& s : aiResults)
            std::cout << "  ✦ " << s << "\n";
    }
    std::cout << "\n";
}

int main() {
    printBanner();

    Trie trie;
    try {
        trie.loadFromFile("data/dictionary.txt");
        std::cout << "  ✔ Dictionary loaded successfully.\n\n";
    } catch (const std::exception& e) {
        std::cerr << "  ✘ " << e.what() << "\n";
        return 1;
    }

    const char* envKey = std::getenv("ANTHROPIC_API_KEY");
    std::string apiKey = envKey ? envKey : "";
    bool aiEnabled = !apiKey.empty();

    if (!aiEnabled)
        std::cout << "  ⚠  ANTHROPIC_API_KEY not set. AI suggestions disabled.\n\n";

    AISuggester* ai = aiEnabled ? new AISuggester(apiKey) : nullptr;

    std::cout << "  Commands: type a prefix to search | ':q' to quit\n";
    std::cout << "  ────────────────────────────────────────\n\n";

    std::string input;
    while (true) {
        std::cout << "  Search> ";
        std::getline(std::cin, input);

        if (input == ":q" || input == "quit" || std::cin.eof()) break;
        if (input.empty()) continue;

        auto trieResults = trie.autocomplete(input, 5);

        std::vector<std::string> trieWords;
        for (auto& [w, _] : trieResults)
            trieWords.push_back(w);

        std::vector<std::string> aiResults;
        if (ai) {
            try {
                aiResults = ai->suggest(input, trieWords);
            } catch (const std::exception& e) {
                std::cerr << "  AI error: " << e.what() << "\n";
            }
        }

        printSuggestions(input, trieResults, aiResults);
    }

    delete ai;
    std::cout << "\n  Goodbye!\n\n";
    return 0;
}
