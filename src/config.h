// All the variables are stored here
#pragma once



// Startup Window
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;
constexpr int WINDOW_MIN_WIDTH = 800;
constexpr int WINDOW_MIN_HEIGHT = 500;
constexpr int TARGET_FPS = 60;
constexpr char* STARTING_THEME = "Default";


// Options
constexpr float MIN_PLAYLIST = 5;
constexpr float MAX_PLAYLIST = 50;
constexpr int FEATURE_COUNT = 9;
inline constexpr char* FEATURE_NAMES[FEATURE_COUNT] = {
    "Energy", "Danceability", "Tempo",
    "Loudness", "Speechiness", "Liveness",
    "Popularity", "Acousticness", "Valence"
};
