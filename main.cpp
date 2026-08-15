#include "raylib.h"

const int WindowWidth = 800;
const int WindowHeight = 450;


struct Player{
    Color Pcolor = BLUE;
    float Height = 40.0;
    float Width = 20.0;
    float PositionX = 100.0;
    float PositionY = 100.0;
    int BaseHP = 100;
    int HPUpgrades = 0;
    float Speed = 400.0;
};

struct Enemy{
    Color Pcolor = RED;
    float Height = 15.0;
    float Width = 15.0;
    float PositionX = 200.0;
    float PositionY = 200.0;
    int BaseHP = 200;
    float Speed = 100.0;
    int HPUpgrades = 0;
};

struct UI{
    float EnemyHPTextSize = 30;
    Color EnemyHPTextColor = RED;
    float EnemyHPPositionY = 420;
    float EnemyHPPositionX = 740;
    float PlayerHPPositionX = 0;
    float PlayerHPPositionY = 0;
    float PlayerHPTextSize = 30;
    Color PlayerHPTextColor = WHITE;
};


void PlayerMovement(Player& player, float dt){
    if (IsKeyDown(KEY_DOWN)){
        player.PositionY += player.Speed * dt;
    }

    if (IsKeyDown(KEY_UP)){
        player.PositionY -= player.Speed * dt;

    }

    if (IsKeyDown(KEY_LEFT)){
        player.PositionX -= player.Speed * dt;
    }

    if (IsKeyDown(KEY_RIGHT)){
        player.PositionX += player.Speed * dt;
    }

    if(player.PositionX >= WindowWidth - player.Width){
        player.PositionX = WindowWidth - player.Width;
    }

    if (player.PositionX <=0){
        player.PositionX = 0;
    }

    if (player.PositionY >= WindowHeight - player.Height){
        player.PositionY = WindowHeight - player.Height;
    }

    if (player.PositionY <=0){
        player.PositionY = 0;
    }

}

void PlayerEnemyOverlap(const Player& player, Enemy& enemy){

    bool Overlapping =
        player.PositionX < enemy.PositionX + enemy.Width&&
        player.PositionX + player.Width < enemy.PositionX&&
        player.PositionY < enemy.PositionY + enemy.Height&&
        player.PositionY + player.Height < enemy.PositionY;
}

int main(){


    InitWindow(WindowWidth, WindowHeight, "First RPG" );


    Player player;
    Enemy enemy;
    UI ui;
    int PlayerHealth = player.BaseHP + player.HPUpgrades;
    int EnemyHealth = enemy.BaseHP + enemy.HPUpgrades;

        while (!WindowShouldClose()){

            float dt = GetFrameTime();

            PlayerMovement(player, dt);


            BeginDrawing();
            ClearBackground(BLACK);
            DrawRectangle(player.PositionX, player.PositionY, player.Width, player.Height, player.Pcolor);
            DrawText(TextFormat("%i", PlayerHealth), ui.PlayerHPPositionX, ui.PlayerHPPositionY, ui.PlayerHPTextSize, ui.PlayerHPTextColor);
            DrawText(TextFormat("%i", EnemyHealth), ui.EnemyHPPositionX, ui.EnemyHPPositionY, ui.EnemyHPTextSize, ui.EnemyHPTextColor);
            DrawRectangle(enemy.PositionX, enemy.PositionY, enemy.Width, enemy.Height, enemy.Pcolor);


            EndDrawing();
        }

    CloseWindow();
}
