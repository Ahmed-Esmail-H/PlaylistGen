#define RAYGUI_IMPLEMENTATION
#include "UI.h"
#include "themes.h"
#include "config.h"
#include "Pages.h"
#include <string>
#include <iterator>
using namespace std;


enum Screen { HOME, SEARCH, RESULTS };
static Screen screen = HOME;
static bool themeMenuOpen = false;
static int themeIndex = 0;
static string names;


// Layout Helpers
Rectangle centeredRect(float x, float y, float width, float height) // this method is made to help center the buttons
{
    return Rectangle{ x - width / 2, y - height / 2, width, height };
}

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



// UI Functions
void themePopup(float w)
{
    static int scrollIndex = 0;
    Rectangle box = { w - 220, 55, 210, 420 };

    if (GuiWindowBox(box, "Theme"))
        themeMenuOpen = false;

    int previous = themeIndex;
    GuiListView(Rectangle{ box.x + 5, box.y + 30, box.width - 10, box.height - 35 },
        names.c_str(), &scrollIndex, &themeIndex);

    if (themeIndex < 0)
        themeIndex = previous;
    if (themeIndex != previous)
        next(themes.begin(), themeIndex)->second();
}



void welcomePage(float w, float h, Screen& screen)
{
    centeredText("Welcome to PlaylistGen", w / 2, h / 2 - 100, 40);

    if (centeredButton(w / 2, h / 2, 280, 70, "Generate your playlist!", 20))
        screen = SEARCH;
}

void searchPage(float w, float h, Screen& screen)
{
    PageResult r = drawSearchPage(w, h);
    if (r == PAGE_HOME)    screen = HOME;
    if (r == PAGE_RESULTS) screen = RESULTS;
}

void resultsPage(float w, float h, Screen& screen)
{
    if (drawResultsPage(w, h) == PAGE_SEARCH)
        screen = SEARCH;
}


// main functions
void UISetup()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "PlaylistGen");
    SetWindowMinSize(WINDOW_MIN_WIDTH, WINDOW_MIN_HEIGHT);
    SetTargetFPS(TARGET_FPS);

    names = themeNames();
    loadAppData();
    bool themeMenuOpen = false;
    themeIndex = (int)distance(themes.begin(), themes.find("Default"));
}

void Draw(float w, float h)
{
    switch (screen)
    {
    case HOME:   welcomePage(w, h, screen); break;
    case SEARCH: searchPage(w, h, screen);  break;
    case RESULTS: resultsPage(w, h, screen); break;
    }

    GuiUnlock();

    if (GuiButton(Rectangle{ w - 50, 10, 40, 40 }, GuiIconText(ICON_COLOR_BUCKET, NULL)))
        themeMenuOpen = !themeMenuOpen;

    if (themeMenuOpen)
        themePopup(w);
}
