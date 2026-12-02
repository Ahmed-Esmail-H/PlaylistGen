#include "DatasetLoader.h"
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <limits>
#include <iostream>
#include <unordered_set>
namespace
{
std::vector<std::string> parseCsvLine(const std::string& line)
{
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i)
    {
        char c = line[i];
        if (inQuotes)
        {
            if (c == '"')
            {
                if (i + 1 < line.size() && line[i + 1] == '"')
                {
                    current.push_back('"');
                    ++i;
                }
                else
                {
                    inQuotes = false;
                }
            }
            else
            {
                current.push_back(c);
            }
        }
        else
        {
            if (c == '"')
            {
                inQuotes = true;
            }
            else if (c == ',')
            {
                fields.push_back(current);
                current.clear();
            }
            else if (c != '\r')
            {
                current.push_back(c);
            }
        }
    }

    fields.push_back(current);
    return fields;
}

bool safeStof(const std::string& s, float& out)
{
    try
    {
        std::size_t idx = 0;
        float val = std::stof(s, &idx);
        if (idx == 0)
            return false;
        out = val;
        return true;
    }
    catch (...)
    {
        return false;
    }
}
}

std::vector<Song> loadSongsCsv(const std::string& filepath)
{
    std::ifstream file(filepath);
    std::vector<Song> songs;
    if (!file.is_open())
    {
        std::cerr << "Failed to open CSV: " << filepath << "\n";
        return songs;
    }

    std::string headerLine;
    if (!std::getline(file, headerLine))
        return songs;

    std::vector<std::string> headers = parseCsvLine(headerLine);
    std::unordered_map<std::string, std::size_t> col;
    for (std::size_t i = 0; i < headers.size(); ++i)
        col[headers[i]] = i;

    auto getField = [&](const std::vector<std::string>& row, const std::string& name) -> std::string {
        auto it = col.find(name);
        if (it == col.end() || it->second >= row.size())
            return "";
        return row[it->second];
    };

    songs.reserve(114500);

    const char* featNames[FEAT_COUNT] = {
        "danceability", "popularity", "energy", "loudness",
        "speechiness", "liveness", "tempo", "valence", "acousticness"
    };

    
    std::unordered_set<std::string> seen;
    
    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        std::vector<std::string> row = parseCsvLine(line);

        Song s;
        s.track_id    = getField(row, "track_id");
        s.artists     = getField(row, "artists");
        s.album_name  = getField(row, "album_name");
        s.track_name  = getField(row, "track_name");
        s.track_genre = getField(row, "track_genre");

        if (s.track_id.empty() || s.track_name.empty())
            continue;

        s.rawFeatures.resize(FEAT_COUNT, 0.0f);
        bool validRow = true;
        for (int f = 0; f < FEAT_COUNT; ++f)
        {
            float val = 0.0f;
            if (!safeStof(getField(row, featNames[f]), val))
            {
                validRow = false;
                break;
            }
            s.rawFeatures[f] = val;
        }

        if (validRow && seen.insert(s.track_name + "|" + s.artists).second)
            songs.push_back(std::move(s));
    }

    return songs;
}

void normalizeFeatures(std::vector<Song>& songs)
{
    if (songs.empty())
        return;

    std::vector<float> minVals(FEAT_COUNT, std::numeric_limits<float>::max());
    std::vector<float> maxVals(FEAT_COUNT, std::numeric_limits<float>::lowest());

    for (const Song& s : songs)
    {
        for (int f = 0; f < FEAT_COUNT; ++f)
        {
            minVals[f] = std::min(minVals[f], s.rawFeatures[f]);
            maxVals[f] = std::max(maxVals[f], s.rawFeatures[f]);
        }
    }

    for (Song& s : songs)
    {
        s.scaledFeatures.resize(FEAT_COUNT, 0.0f);
        for (int f = 0; f < FEAT_COUNT; ++f)
        {
            float span = maxVals[f] - minVals[f];
            s.scaledFeatures[f] = (span > 0.0f)
                ? (s.rawFeatures[f] - minVals[f]) / span
                : 0.0f;
        }
    }
}
