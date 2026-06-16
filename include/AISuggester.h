#pragma once
#include <string>
#include <vector>

class AISuggester {
public:
    AISuggester(const std::string& apiKey);
    std::vector<std::string> suggest(
        const std::string& prefix,
        const std::vector<std::string>& trieHints
    );
private:
    std::string apiKey;
    std::string buildPrompt(const std::string& prefix,
                            const std::vector<std::string>& hints) const;
};
