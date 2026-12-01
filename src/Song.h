#pragma once
#include <string>
#include <vector>

enum FeatureIndex : int {
    FEAT_DANCEABILITY = 0,
    FEAT_POPULARITY,
    FEAT_ENERGY,
    FEAT_LOUDNESS,
    FEAT_SPEECHINESS,
    FEAT_LIVENESS,
    FEAT_TEMPO,
    FEAT_VALENCE,
    FEAT_ACOUSTICNESS,
    FEAT_COUNT
};

struct Song {
    std::string track_id;
    std::string artists;
    std::string album_name;
    std::string track_name;
    std::string track_genre;

    // Raw values from CSV (size FEAT_COUNT)
    std::vector<float> rawFeatures;

    // Min-max scaled to [0.0f, 1.0f] across the dataset (size FEAT_COUNT)
    std::vector<float> scaledFeatures;
};