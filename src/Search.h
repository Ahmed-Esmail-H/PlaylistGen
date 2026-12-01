#pragma once
#include <string>
#include <vector>
#include "Song.h"

std::vector<int> searchSongs(const std::vector<Song>& songs, const std::string& text, size_t maxResults = 20);
