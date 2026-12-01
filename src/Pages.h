#pragma once

enum PageResult { PAGE_STAY, PAGE_HOME, PAGE_SEARCH, PAGE_RESULTS };

void loadAppData();
PageResult drawSearchPage(float w, float h);
PageResult drawResultsPage(float w, float h);
