#pragma once
#include "raylib.h"
#include "config.h"
#include "DatasetLoader.h"
#include "MergeSort.h"
#include "MaxHeap.h"
#include <string>
#include <vector>

class UI
{
	std::vector<Song> songs;
	enum Screen { HOME, SEARCH, OPTIONS, RESULTS };
	Screen screen = HOME;

	// Theme
	bool themeMenuOpen = false;
	int themeIndex = 0;
	int themeScroll = 0;
	std::string themeList;

	// Search
	char searchText[100] = "";
	bool searchEditing = true;
	std::string lastSearch;
	std::vector<int> selected;
	std::vector<int> results;

	// Options
	bool useFeature[FEATURE_COUNT] = { true, true, true, false, false, false, false, false, false };
	float playlistSize = 20;
	int method = 2;
	Vector2 genreScroll = { 0, 0 };
	std::vector<std::string> genres;
	std::vector<bool> genreSelected;

	// Results
	std::vector<SongScore> heapResult, mergeResult;
	double heapTime = 0, mergeTime = 0;
	bool resultsMatch = false;
	int songsCompared = 0;
	Vector2 resultsScroll = { 0, 0 };

	// Pages and Popup
	void welcomePage(float w, float h);
	void searchPage(float w, float h);
	void optionsPage(float w, float h);
	void resultPage(float w, float h);
	void themePopup(float w);
	void generate();

public:
	UI();
	~UI();
	void Draw(float w, float h);
};


// Helper
bool centeredButton(float x, float y, float width, float height, const char* text, int fontSize = 0);
void centeredText(const char* text, float x, float y, float fontSize);
Rectangle centeredRect(float x, float y, float width, float height);
std::vector<std::string> buildGenres(const std::vector<Song>& songs);
