#pragma once
#include <string>
#include <vector>
#include "Song.h"

std::vector<Song> loadSongsCsv(const std::string& filepath);

void normalizeFeatures(std::vector<Song>& songs);