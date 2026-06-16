#include "AISuggester.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <sstream>
#include <stdexcept>

using json = nlohmann::json;

static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* s) {
    s->append((char*)contents, size * nmemb);
    return size * nmemb;
}

AISuggester::AISuggester(const std::string& key) : apiKey(key) {}

std::string AISuggester::buildPrompt(const std::string& prefix,
                                     const std::vector<std::string>& hints) const {
    std::ostringstream oss;
    oss << "The user is typing the prefix: \"" << prefix << "\".\n";
    if (!hints.empty()) {
        oss << "Our local dictionary already suggests: ";
        for (size_t i = 0; i < hints.size(); ++i)
            oss << hints[i] << (i + 1 < hints.size() ? ", " : "");
        oss << ".\n";
    }
    oss << "Suggest 5 additional meaningful English words or short phrases "
           "that start with \"" << prefix << "\". "
           "Return ONLY a JSON array of strings, no explanation.";
    return oss.str();
}

std::vector<std::string> AISuggester::suggest(
    const std::string& prefix,
    const std::vector<std::string>& trieHints)
{
    CURL* curl = curl_easy_init();
    if (!curl) throw std::runtime_error("Failed to init curl");

    std::string responseBody;

    json payload = {
        {"model", "claude-sonnet-4-6"},
        {"max_tokens", 256},
        {"messages", {{{"role", "user"}, {"content", buildPrompt(prefix, trieHints)}}}}
    };

    std::string payloadStr = payload.dump();

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, ("x-api-key: " + apiKey).c_str());
    headers = curl_slist_append(headers, "anthropic-version: 2023-06-01");

    curl_easy_setopt(curl, CURLOPT_URL, "https://api.anthropic.com/v1/messages");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payloadStr.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseBody);

    CURLcode res = curl_easy_perform(curl);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK)
        throw std::runtime_error(std::string("curl error: ") + curl_easy_strerror(res));

    json resp = json::parse(responseBody);
    std::string text = resp["content"][0]["text"];

    auto start = text.find('[');
    auto end   = text.rfind(']');
    if (start == std::string::npos || end == std::string::npos)
        return {};

    json arr = json::parse(text.substr(start, end - start + 1));
    std::vector<std::string> suggestions;
    for (auto& item : arr)
        suggestions.push_back(item.get<std::string>());

    return suggestions;
}
