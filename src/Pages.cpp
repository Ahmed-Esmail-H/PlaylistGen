#include "Pages.h"
#include <string>
#include <vector>
#include "raylib.h"
#include "raygui.h"
#include "DatasetLoader.h"
#include "Recommender.h"
#include "Scoring.h"
#include "Search.h"
#include "Song.h"

static std::vector<Song> songs;
static bool dataLoaded = false;

// search page
static char query[64] = "";
static bool queryEditing = false;
static std::vector<int> found;
static std::vector<int> picked;
static std::string foundText, pickedText;
static int foundScroll = 0, foundActive = -1;
static int pickedScroll = 0, pickedActive = -1;
static ScoreOptions options;
static int playlistSize = 10;
static std::string message;

// results page
static Recommendation result;
static std::string resultText;
static int resultScroll = 0, resultActive = -1;
static std::string copiedMessage;

static const char* featureNames[FEAT_COUNT] = {
    "Danceability", "Popularity", "Energy", "Loudness", "Speechiness",
    "Liveness", "Tempo", "Valence", "Acousticness"
};

static std::string songLine(int index)
{
    std::string line = songs[index].track_name + " - " + songs[index].artists;
    for (char& c : line)
        if (c == ';')
            c = ',';
    return line;
}

static std::string joinLines(const std::vector<int>& indexes, bool numbered)
{
    std::string text;
    for (size_t i = 0; i < indexes.size(); ++i)
    {
        if (i > 0)
            text += ";";
        if (numbered)
            text += std::to_string(i + 1) + ". ";
        text += songLine(indexes[i]);
    }
    return text;
}

static const char* listText(const std::string& text)
{
    return text.empty() ? nullptr : text.c_str();
}

void loadAppData()
{
    songs = loadSongsCsv(DATA_PATH);
    normalizeFeatures(songs);
    dataLoaded = !songs.empty();
}

PageResult drawSearchPage(float w, float h)
{
    PageResult next = PAGE_STAY;
    float m = 20;
    float colW = (w - 3 * m) / 2;
    float rightX = 2 * m + colW;
    float listTop = 125;
    float listBottom = h - 200;

    if (GuiButton({ 10, 10, 150, 30 }, "return"))
        next = PAGE_HOME;

    if (!dataLoaded)
    {
        GuiLabel({ m, 60, w - 2 * m, 30 }, "Could not load the song data (data/dataset.csv)");
        return next;
    }

    // search box
    GuiLabel({ m, 40, 300, 20 }, "Search for a song or artist");
    bool wasEditing = queryEditing;
    bool pressedEnter = false;
    if (GuiTextBox({ m, 62, colW - 110, 30 }, query, 64, queryEditing))
    {
        queryEditing = !queryEditing;
        if (wasEditing)
            pressedEnter = true;
    }
    bool pressedSearch = GuiButton({ m + colW - 100, 62, 100, 30 }, "Search");
    if (pressedEnter || pressedSearch)
    {
        found = searchSongs(songs, query, 50);
        foundText = joinLines(found, false);
        foundActive = -1;
        foundScroll = 0;
    }

    // the two lists
    GuiLabel({ m, listTop - 22, colW, 20 }, "Search results");
    GuiListView({ m, listTop, colW, listBottom - listTop }, listText(foundText), &foundScroll, &foundActive);
    GuiLabel({ rightX, listTop - 22, colW, 20 }, "Songs you like");
    GuiListView({ rightX, listTop, colW, listBottom - listTop }, listText(pickedText), &pickedScroll, &pickedActive);

    if (GuiButton({ m, listBottom + 5, 160, 30 }, "Add selected"))
    {
        if (foundActive >= 0 && foundActive < (int)found.size())
        {
            int index = found[foundActive];
            bool already = false;
            for (int p : picked)
                if (songs[p].track_id == songs[index].track_id)
                    already = true;
            if (!already)
            {
                picked.push_back(index);
                pickedText = joinLines(picked, false);
            }
        }
    }
    if (GuiButton({ rightX, listBottom + 5, 160, 30 }, "Remove selected"))
    {
        if (pickedActive >= 0 && pickedActive < (int)picked.size())
        {
            picked.erase(picked.begin() + pickedActive);
            pickedText = joinLines(picked, false);
            pickedActive = -1;
        }
    }

    // features
    GuiLabel({ m, listBottom + 42, 400, 20 }, "Features to match on");
    float cellW = (w - 2 * m) / 5;
    for (int f = 0; f < FEAT_COUNT; ++f)
    {
        float x = m + (f % 5) * cellW;
        float y = listBottom + 68 + (f / 5) * 25;
        bool on = options.useFeature[f];
        GuiCheckBox({ x, y, 18, 18 }, featureNames[f], &on);
        options.useFeature[f] = on;
    }

    // playlist size and generate
    float bottomY = h - 50;
    if (GuiButton({ m, bottomY, 30, 30 }, "-") && playlistSize > 5)
        playlistSize -= 5;
    GuiLabel({ m + 40, bottomY, 140, 30 }, TextFormat("Playlist size: %d", playlistSize));
    if (GuiButton({ m + 185, bottomY, 30, 30 }, "+") && playlistSize < 100)
        playlistSize += 5;

    GuiLabel({ m + 235, bottomY, w - 2 * m - 470, 30 }, message.c_str());

    if (GuiButton({ w - m - 200, bottomY - 5, 200, 40 }, "Generate playlist"))
    {
        bool anyFeature = false;
        for (int f = 0; f < FEAT_COUNT; ++f)
            if (options.useFeature[f])
                anyFeature = true;

        if (picked.empty())
            message = "Add at least one song first";
        else if (!anyFeature)
            message = "Turn on at least one feature";
        else
        {
            message = "";
            result = recommend(songs, picked, options, playlistSize);
            resultText = joinLines(result.songs, true);
            resultActive = -1;
            resultScroll = 0;
            copiedMessage = "";
            next = PAGE_RESULTS;
        }
    }

    return next;
}

PageResult drawResultsPage(float w, float h)
{
    PageResult next = PAGE_STAY;
    float m = 20;

    if (GuiButton({ 10, 10, 150, 30 }, "back"))
        next = PAGE_SEARCH;

    GuiLabel({ m, 50, w - 2 * m, 20 }, "Your playlist");
    GuiLabel({ m, 72, w - 2 * m, 20 },
             TextFormat("Merge sort: %.3f ms     Max heap: %.3f ms     Same playlist: %s",
                        result.mergeSortMs, result.heapMs, result.methodsMatch ? "yes" : "NO"));

    GuiListView({ m, 105, w - 2 * m, h - 105 - 75 }, listText(resultText), &resultScroll, &resultActive);

    if (GuiButton({ m, h - 60, 220, 40 }, "Copy Spotify link"))
    {
        if (resultActive >= 0 && resultActive < (int)result.songs.size())
        {
            std::string link = "https://open.spotify.com/track/" + songs[result.songs[resultActive]].track_id;
            SetClipboardText(link.c_str());
            copiedMessage = "Copied: " + link;
        }
        else
            copiedMessage = "Click a song first";
    }
    GuiLabel({ m + 235, h - 60, w - 2 * m - 235, 40 }, copiedMessage.c_str());

    return next;
}
