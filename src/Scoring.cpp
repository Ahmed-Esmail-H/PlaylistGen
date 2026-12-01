#include "Scoring.h"
#include <cmath>
#include <unordered_set>

std::vector<float> buildProfile(const std::vector<Song>& songs, const std::vector<int>& chosen)
{
    std::vector<float> profile(FEAT_COUNT, 0.0f);
    int count = 0;

    for (int idx : chosen)
    {
        if (idx < 0 || idx >= (int)songs.size())
            continue;
        if (songs[idx].scaledFeatures.size() != FEAT_COUNT)
            continue;

        for (int f = 0; f < FEAT_COUNT; ++f)
            profile[f] += songs[idx].scaledFeatures[f];
        ++count;
    }

    if (count == 0)
        return {};

    for (int f = 0; f < FEAT_COUNT; ++f)
        profile[f] /= count;
    return profile;
}

float songDistance(const Song& song, const std::vector<float>& profile, const ScoreOptions& options)
{
    float sum = 0.0f;
    for (int f = 0; f < FEAT_COUNT; ++f)
    {
        if (!options.useFeature[f])
            continue;
        float diff = song.scaledFeatures[f] - profile[f];
        sum += diff * diff;
    }
    return std::sqrt(sum);
}

std::vector<SongScore> scoreSongs(const std::vector<Song>& songs, const std::vector<int>& chosen,
                                  const ScoreOptions& options)
{
    std::vector<SongScore> scores;

    bool anyFeature = false;
    for (int f = 0; f < FEAT_COUNT; ++f)
        if (options.useFeature.size() == FEAT_COUNT && options.useFeature[f])
            anyFeature = true;

    std::vector<float> profile = buildProfile(songs, chosen);
    if (profile.empty() || !anyFeature)
        return scores;

    std::unordered_set<std::string> chosenIds;
    for (int idx : chosen)
        if (idx >= 0 && idx < (int)songs.size())
            chosenIds.insert(songs[idx].track_id);

    scores.reserve(songs.size());
    for (int i = 0; i < (int)songs.size(); ++i)
    {
        const Song& s = songs[i];
        if (s.scaledFeatures.size() != FEAT_COUNT)
            continue;
        if (!options.genre.empty() && s.track_genre != options.genre)
            continue;
        if (chosenIds.count(s.track_id))
            continue;

        scores.push_back({songDistance(s, profile, options), i});
    }
    return scores;
}
