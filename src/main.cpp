#include "raylib.h"
#include "raygui.h"
#include "UI.h"


int main()
{
    UI ui;
    
    while (!WindowShouldClose())
    {

        BeginDrawing();
            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
            ui.Draw((float)GetScreenWidth(), (float)GetScreenHeight());
        EndDrawing();
    }

    CloseWindow();
    return 0;
}