#include "Search.h"
#include <cctype>
#include <sstream>
#include <unordered_set>

static bool containsIgnoreCase(const std::string& text, const std::string& word)
{
    if (word.size() > text.size())
        return false;

    for (size_t i = 0; i + word.size() <= text.size(); ++i)
    {
        size_t j = 0;
        while (j < word.size() &&
               std::tolower((unsigned char)text[i + j]) == std::tolower((unsigned char)word[j]))
            ++j;
        if (j == word.size())
            return true;
    }
    return false;
}

std::vector<int> searchSongs(const std::vector<Song>& songs, const std::string& text, size_t maxResults)
{
    std::vector<int> results;

    std::vector<std::string> words;
    std::istringstream stream(text);
    std::string word;
    while (stream >> word)
        words.push_back(word);

    if (words.empty())
        return results;

    std::unordered_set<std::string> seen;
    for (int i = 0; i < (int)songs.size() && results.size() < maxResults; ++i)
    {
        const Song& s = songs[i];

        bool matches = true;
        for (const std::string& w : words)
        {
            if (!containsIgnoreCase(s.track_name, w) && !containsIgnoreCase(s.artists, w))
            {
                matches = false;
                break;
            }
        }

        if (matches && seen.insert(s.track_id).second)
            results.push_back(i);
    }
    return results;
}
