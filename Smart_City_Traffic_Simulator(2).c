/* Smart City Traffic Management Simulator - Windows/Desktop version
 * Requires raylib: https://www.raylib.com/
 * Controls: A/D/W/S add cars; E add ambulance; SPACE toggle auto/manual;
 *           1-4 select green direction in manual mode; ESC exits.
 */
#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>

#define W 1000
#define H 700
#define MAX_CARS 80

typedef struct { Vector2 p; int dir; float speed; bool ambulance; } Vehicle;
static Vehicle cars[MAX_CARS];
static int carCount = 0;
static bool automatic = true;
static int greenDir = 0; /* 0 northbound, 1 eastbound, 2 southbound, 3 westbound */
static float phaseTime = 0;
static int totalSpawned = 0;

static void AddVehicle(int dir, bool ambulance) {
    if (carCount >= MAX_CARS) return;
    Vehicle v = {0}; v.dir = dir; v.ambulance = ambulance;
    v.speed = ambulance ? 150.0f : 95.0f;
    if (dir == 0) v.p = (Vector2){470, -35};
    if (dir == 1) v.p = (Vector2){1035, 325};
    if (dir == 2) v.p = (Vector2){530, 735};
    if (dir == 3) v.p = (Vector2){-35, 375};
    cars[carCount++] = v; totalSpawned++;
}
static Color SignalColor(int dir) { return greenDir == dir ? GREEN : RED; }
static void DrawCar(Vehicle v) {
    Color c = v.ambulance ? WHITE : (v.dir % 2 ? ORANGE : SKYBLUE);
    Rectangle r;
    if (v.dir == 0 || v.dir == 2) r = (Rectangle){v.p.x-11, v.p.y-20, 22, 40};
    else r = (Rectangle){v.p.x-20, v.p.y-11, 40, 22};
    DrawRectangleRounded(r, 0.25f, 5, c);
    if (v.ambulance) DrawRectangle((int)(v.p.x-4), (int)(v.p.y-3), 8, 6, RED);
    else DrawRectangle((int)(v.p.x-5), (int)(v.p.y-4), 10, 8, DARKBLUE);
}
static void Update(float dt) {
    if (automatic) {
        phaseTime += dt;
        if (phaseTime >= 5.0f) { phaseTime = 0; greenDir = (greenDir + 1) % 4; }
    }
    for (int i=0; i<carCount; ) {
        Vehicle *v = &cars[i];
        bool green = (v->dir == greenDir);
        float s = v->speed * (green ? 1.0f : 0.12f);
        if (v->dir == 0) v->p.y += s*dt;
        if (v->dir == 1) v->p.x -= s*dt;
        if (v->dir == 2) v->p.y -= s*dt;
        if (v->dir == 3) v->p.x += s*dt;
        bool gone = v->p.x < -70 || v->p.x > W+70 || v->p.y < -70 || v->p.y > H+70;
        if (gone) { cars[i] = cars[--carCount]; continue; }
        i++;
    }
}
static void DrawScene(void) {
    ClearBackground((Color){35, 125, 78, 255});
    DrawRectangle(0, 270, W, 160, (Color){55,55,62,255});
    DrawRectangle(420, 0, 160, H, (Color){55,55,62,255});
    for (int x=0; x<W; x+=70) DrawRectangle(x, 348, 36, 4, GOLD);
    for (int y=0; y<H; y+=70) DrawRectangle(498, y, 4, 36, GOLD);
    DrawRectangle(0, 260, W, 8, LIGHTGRAY); DrawRectangle(0, 432, W, 8, LIGHTGRAY);
    DrawRectangle(410, 0, 8, H, LIGHTGRAY); DrawRectangle(582, 0, 8, H, LIGHTGRAY);
    DrawText("SMART CITY  |  TRAFFIC MANAGEMENT", 22, 18, 25, WHITE);
    DrawText(automatic ? "MODE: AUTOMATIC" : "MODE: MANUAL", 25, 55, 18, YELLOW);
    DrawText(TextFormat("Vehicles on road: %d   Total generated: %d", carCount, totalSpawned), 25, 82, 18, WHITE);
    DrawText("A/D/W/S: add car   E: ambulance   SPACE: mode   1-4: signal", 25, 650, 16, WHITE);
    DrawCircle(450, 235, 13, SignalColor(0)); DrawCircle(605, 300, 13, SignalColor(1));
    DrawCircle(550, 465, 13, SignalColor(2)); DrawCircle(395, 400, 13, SignalColor(3));
    DrawText("N", 438, 210, 14, WHITE); DrawText("E", 625, 290, 14, WHITE);
    DrawText("S", 540, 485, 14, WHITE); DrawText("W", 370, 390, 14, WHITE);
    for (int i=0; i<carCount; i++) DrawCar(cars[i]);
    DrawRectangleRounded((Rectangle){760, 90, 205, 125}, 0.12f, 8, (Color){20,35,45,220});
    DrawText("SIGNAL STATUS", 778, 105, 17, WHITE);
    DrawText(TextFormat("GREEN: %s", (const char*[]){"NORTH","EAST","SOUTH","WEST"}[greenDir]), 778, 137, 18, GREEN);
    DrawText(automatic ? TextFormat("Next change: %.1fs", 5.0f-phaseTime) : "Manual control", 778, 169, 15, LIGHTGRAY);
}
int main(void) {
    InitWindow(W, H, "Smart City Traffic Management Simulator"); SetTargetFPS(60);
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (IsKeyPressed(KEY_SPACE)) { automatic = !automatic; phaseTime = 0; }
        if (IsKeyPressed(KEY_ONE) && !automatic) greenDir=0;
        if (IsKeyPressed(KEY_TWO) && !automatic) greenDir=1;
        if (IsKeyPressed(KEY_THREE) && !automatic) greenDir=2;
        if (IsKeyPressed(KEY_FOUR) && !automatic) greenDir=3;
        if (IsKeyPressed(KEY_W)) AddVehicle(0,false);
        if (IsKeyPressed(KEY_D)) AddVehicle(1,false);
        if (IsKeyPressed(KEY_S)) AddVehicle(2,false);
        if (IsKeyPressed(KEY_A)) AddVehicle(3,false);
        if (IsKeyPressed(KEY_E)) AddVehicle(GetRandomValue(0,3),true);
        Update(dt);
        BeginDrawing(); DrawScene(); EndDrawing();
    }
    CloseWindow(); return 0;
}
