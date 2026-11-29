#include "raylib.h"
#include "raygui.h"
#include "UI.h"


int main()
{
    UISetup();
    
    while (!WindowShouldClose())
    {

        BeginDrawing();
            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

            Draw((float)GetScreenWidth(), (float)GetScreenHeight());

        EndDrawing();
    }

    CloseWindow();
    return 0;
}