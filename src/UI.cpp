#define RAYGUI_IMPLEMENTATION
#include "UI.h"
#include "themes.h"
#include "config.h"
#include <string>
#include <iterator>
#include <algorithm>
#include <set>
using namespace std;

UI::UI()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PlaylistGen");
    SetWindowMinSize(WINDOW_MIN_WIDTH, WINDOW_MIN_HEIGHT);
    SetTargetFPS(TARGET_FPS);

    themeList = themeNames();

    auto it = themes.find(STARTING_THEME);
    if (it == themes.end())
        it = themes.find("Default");

    themeIndex = (int)distance(themes.begin(), it);
    it->second();

    songs = loadSongsCsv(DATA_PATH);
    normalizeFeatures(songs);

    genres = buildGenres(songs);

    genreSelected.push_back(true);
    for (int i = 1; i < genres.size(); i++)
        genreSelected.push_back(false);
}

UI::~UI()
{
    CloseWindow();
}

void UI::Draw(float w, float h)
{
    if (themeMenuOpen) GuiLock();

    switch (screen)
    {
    case HOME:   welcomePage(w, h); break;
    case SEARCH: searchPage(w, h);  break;
    case OPTIONS: optionsPage(w, h);  break;
    case RESULTS: resultPage(w, h);  break;
    default: break;
    }

    GuiUnlock();

    if (GuiButton(Rectangle{ w - 50, 10, 40, 40 }, GuiIconText(ICON_COLOR_BUCKET, NULL)))
        themeMenuOpen = !themeMenuOpen;

    if (themeMenuOpen)
        themePopup(w);
}

void UI::welcomePage(float w, float h)
{
    centeredText("Welcome to PlaylistGen", w / 2, h / 2 - 100, 40);

    if (centeredButton(w / 2, h / 2, 280, 70, "Generate your playlist!", 20))
        screen = SEARCH;
}

void UI::searchPage(float w, float h)
{
    float margin = 20;
    float leftW = w * 0.6f;
    float rightX = leftW + margin;

    Rectangle searchBox{ margin,90,leftW - margin,40 };
    Rectangle resultsBox{ margin, 150, leftW - margin, h - 170 };
    Rectangle selectedBox{ rightX, 90, w - rightX - margin, h - 160 };
    Rectangle nextBtn{ rightX, h - 60, w - rightX - margin, 40 };


    if (GuiButton({ 10, 10, 150, 30 }, "back"))
        screen = HOME;

    centeredText("Search for songs you like", w / 2, 40, 30);


    if (GuiTextBox(searchBox, searchText, sizeof(searchText), searchEditing))
        searchEditing = !searchEditing;

    if (searchText[0] == '\0') // hint in the search box
    {
        Font font = GuiGetFont();
        float fontSize = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
        float spacing = (float)GuiGetStyle(DEFAULT, TEXT_SPACING);
        Color hint = Fade(GetColor(GuiGetStyle(TEXTBOX, TEXT_COLOR_NORMAL)), 0.5f);
        Vector2 pos = { searchBox.x + 8, searchBox.y + (searchBox.height - fontSize) / 2 };
        DrawTextEx(font, "e.g. Bohemian Rhapsody", pos, fontSize, spacing, hint);
    }

    if (lastSearch != searchText)
    {
        lastSearch = searchText;
    }

    GuiGroupBox(resultsBox, "Search results");
    GuiGroupBox(selectedBox, "Selected songs");

    //if (selected.empty())         // TEMP: uncomment to prevent 0 songs input
    //    GuiDisable();

    if (GuiButton(nextBtn, "Next"))
        screen = OPTIONS;

    GuiEnable();
}

void UI::optionsPage(float w, float h)
{
    // Layout
    float margin = 20; // space between the boxes and the window
    float gap = 15; // space between boxes
    float spacing = 12; // space inside a box between its border and content
    float methodW = 180; // width of Method column

    Rectangle generateBtn = centeredRect(w / 2, h - margin - 25, 300, 50);
    Rectangle sizeBox = { margin, generateBtn.y - gap - 65, w - 2 * margin, 65 };

    float middleY = sizeBox.y - gap - 160;
    Rectangle methodBox{ w - margin - methodW, middleY, methodW, 160 };
    Rectangle featuresBox{ margin, middleY, methodBox.x - gap - margin, 160 };

    float genreTop = 55;
    Rectangle genreBox{ margin, genreTop, w - 2 * margin, middleY - gap - genreTop };


    // top
    if (GuiButton({ 10, 10, 150, 30 }, "back"))
        screen = SEARCH;

    centeredText("Customize your playlist", w / 2, 25, 30);


    // Genre
    float tileW = 130;
    float tileH = 35;
    float contentW = genreBox.width - 20; // space for scrollbar
    int cols = max(1, (int)((contentW - spacing) / (tileW + spacing)));
    int rows = ((int)genres.size() + cols - 1) / cols;
    Rectangle content = { 0, 0, contentW, spacing + rows * (tileH + spacing) };

    Rectangle view;
    GuiScrollPanel(genreBox, "Genre", content, &genreScroll, &view);

    bool wasLocked = GuiIsLocked();
    if (!CheckCollisionPointRec(GetMousePosition(), view))
        GuiLock();

    bool anySelected = false;

    BeginScissorMode((int)view.x, (int)view.y, (int)view.width, (int)view.height);
    for (int i = 0; i < (int)genres.size(); i++)
    {
        int col = i % cols;
        int row = i / cols;
        Rectangle r{ view.x + genreScroll.x + spacing + col * (tileW + spacing),
                      view.y + genreScroll.y + spacing + row * (tileH + spacing),
                      tileW, tileH };

        bool active = genreSelected[i];
        GuiToggle(r, genres[i].c_str(), &active);
        if (active != genreSelected[i])
        {
            genreSelected[i] = active;

            if (i == 0 && active) // if "Any" turned on then turn on every other genre
                fill(genreSelected.begin() + 1, genreSelected.end(), false);
            else if (i != 0 && active) // if a genre turned on then turn off "Any"
                genreSelected[0] = false;
        }

        if (genreSelected[i])
            anySelected = true;
    }
    EndScissorMode();

    if (!anySelected)
        genreSelected[0] = true;

    if (!wasLocked) GuiUnlock();


    // Features
    GuiGroupBox(featuresBox, "Match on");

    float toggleW = (featuresBox.width - spacing * 4) / 3;
    for (int i = 0; i < FEATURE_COUNT; i++)
    {
        int col = i % 3;
        int row = i / 3;

        Rectangle r{ featuresBox.x + spacing + col * (toggleW + spacing),
                     featuresBox.y + 20 + row * (tileH + spacing),
                     toggleW, tileH };

        GuiToggle(r, FEATURE_NAMES[i], &useFeature[i]);
    }


    // Method
    GuiGroupBox(methodBox, "Method");

    const char* methods[] = { "Heap", "Merge Sort", "Both" };
    for (int i = 0; i < 3; i++)
    {
        bool active = (method == i);

        Rectangle r = { methodBox.x + spacing, methodBox.y + 20 + i * (tileH + spacing),
                        methodW - spacing * 2, tileH };
        
        GuiToggle(r, methods[i], &active);
        if (active)
            method = i;
    }


    // Playlist size
    GuiGroupBox(sizeBox, "Playlist size");

    Rectangle slider{ sizeBox.x + spacing, sizeBox.y + 25, sizeBox.width - spacing * 2 - 50, 25 };
    GuiSlider(slider, NULL, TextFormat("%d", (int)playlistSize),
        &playlistSize, MIN_PLAYLIST, MAX_PLAYLIST);
    playlistSize = roundf(playlistSize);


    // Generate playlist
    bool anyFeature = false;
    for (bool on : useFeature)
        if (on)
            anyFeature = true;
    
    if (!anyFeature)
        GuiDisable();

    if (GuiButton(generateBtn, "Generate playlist!"))
        generate();

    GuiEnable();

    //if (!anyFeature)
    //    centeredText("Pick at least one feature", w / 2, h - 90, 18);
}

void UI::resultPage(float w, float h)
{
    if (GuiButton({ 10, 10, 150, 30 }, "Back"))
        screen = OPTIONS;

    centeredText("Your playlist", w / 2, 55, 30);
}

void UI::themePopup(float w)
{
    Rectangle box = { w - 220, 55, 210, 420 };

    if (GuiWindowBox(box, "Theme"))
        themeMenuOpen = false;

    int previous = themeIndex;
    GuiListView(Rectangle{ box.x + 5, box.y + 30, box.width - 10, box.height - 35 },
        themeList.c_str(), &themeScroll, &themeIndex);

    if (themeIndex < 0) themeIndex = previous;
    if (themeIndex != previous)
        next(themes.begin(), themeIndex)->second();

    // TODO: add button to make the program remember the theme chosen
}

void UI::generate()
{
    // make taste profile
    vector<float> profile;
    for (int i = 0; i < FEATURE_COUNT; i++)
        profile.push_back(0.0f);

    for (int i : selected)
    {
        for (int f = 0; f < FEATURE_COUNT; f++)
            profile[f] += songs[i].scaledFeatures[f];
    }

    for (float& v : profile)
        v /= selected.size();

    // Filter
    bool anyGenre = genreSelected[0];
    set<string> chosenGenres;
    for (int i = 1; i < (int)genres.size(); i++)
    {
        if (genreSelected[i])
            chosenGenres.insert(genres[i]);
    }

    set<int> songsPicked(selected.begin(), selected.end()); // picked is the same as UI->selected

    // Scores
    vector<SongScore> scores;
    scores.reserve(songs.size());

    for (int i = 0; i < (int)songs.size(); i++)
    {
        if (songsPicked.count(i)) // skip user's own songs
            continue;

        if (!anyGenre && chosenGenres.count(songs[i].track_genre) != 0)
            continue;

        float dist = 0;
        for (int f = 0; f < FEATURE_COUNT; f++)
        {
            if (!useFeature[f]) continue;
            float diff = songs[i].scaledFeatures[f] - profile[f];
            dist += diff * diff;
        }
        scores.push_back({ dist, i });
    }
    songsCompared = (int)scores.size();

    }

}























// Helper
bool centeredButton(float x, float y, float width, float height, const char* text, int fontSize)
{
    int defultSize = GuiGetStyle(DEFAULT, TEXT_SIZE);
    if (fontSize > 0)
        GuiSetStyle(DEFAULT, TEXT_SIZE, fontSize);

    bool clicked = GuiButton(centeredRect(x, y, width, height), text);

    GuiSetStyle(DEFAULT, TEXT_SIZE, defultSize);

    return clicked;
}

void centeredText(const char* text, float x, float y, float fontSize)
{
    Font font = GuiGetFont();
    float spacing = (float)GuiGetStyle(DEFAULT, TEXT_SPACING);
    Color color = GetColor(GuiGetStyle(LABEL, TEXT_COLOR_NORMAL));

    Vector2 size = MeasureTextEx(font, text, fontSize, spacing);
    DrawTextEx(font, text, Vector2{ x - size.x / 2, y - size.y / 2 }, fontSize, spacing, color);
}

Rectangle centeredRect(float x, float y, float width, float height)
{
    return Rectangle{ x - width / 2, y - height / 2, width, height };
}

vector<string> buildGenres(const vector<Song>& songs)
{
    set<string> uniqueGenre;
    for (const Song& s : songs)
         if (!s.track_genre.empty())
            uniqueGenre.insert(s.track_genre);

    vector<string> result = { "Any" };
    result.insert(result.end(), uniqueGenre.begin(), uniqueGenre.end());
    return result;
}







