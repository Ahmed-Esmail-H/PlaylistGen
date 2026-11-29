#pragma once
#include "raylib.h"


void UISetup(); 

void Draw(float w, float h);


bool centeredButton(float x, float y, float width, float height, const char* text, int fontSize = 0);

void centeredText(const char* text, float x, float y, float fontSize);


