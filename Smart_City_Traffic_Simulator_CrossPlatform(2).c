/* Smart City Traffic Management Simulator - Desktop + Android browser build
 * Uses raylib. Desktop: compile normally. Web: compile with Emscripten and raylib web support.
 * Keyboard: W/A/S/D add cars, E ambulance, SPACE auto/manual, 1-4 manual signal.
 * Touch: tap the on-screen buttons along the bottom.
 */
#include "raylib.h"
#include <stdbool.h>

#define W 1000
#define H 700
#define MAX_CARS 80

typedef struct { Vector2 p; int dir; float speed; bool ambulance; } Vehicle;
static Vehicle cars[MAX_CARS]; static int carCount=0, totalSpawned=0;
static bool automatic=true; static int greenDir=0; static float phaseTime=0;
static void AddVehicle(int d, bool amb) {
    if(carCount>=MAX_CARS) return;
    Vehicle v={0}; v.dir=d; v.ambulance=amb; v.speed=amb?150:95;
    if(d==0) v.p=(Vector2){470,-35}; if(d==1) v.p=(Vector2){1035,325};
    if(d==2) v.p=(Vector2){530,735}; if(d==3) v.p=(Vector2){-35,375};
    cars[carCount++]=v; totalSpawned++;
}
static bool Hit(Rectangle r) { return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(),r); }
static void UpdateWorld(float dt) {
    if(automatic) { phaseTime+=dt; if(phaseTime>=5) { phaseTime=0; greenDir=(greenDir+1)%4; } }
    for(int i=0;i<carCount;) {
        Vehicle *v=&cars[i]; float s=v->speed*(v->dir==greenDir?1.0f:0.12f);
        if(v->dir==0) v->p.y+=s*dt; if(v->dir==1) v->p.x-=s*dt;
        if(v->dir==2) v->p.y-=s*dt; if(v->dir==3) v->p.x+=s*dt;
        if(v->p.x < -70 || v->p.x > W+70 || v->p.y < -70 || v->p.y > H+70) { cars[i]=cars[--carCount]; continue; }
        i++;
    }
}
static void DrawCar(Vehicle v) {
    Color c=v.ambulance?WHITE:(v.dir%2?ORANGE:SKYBLUE); Rectangle r;
    if(v.dir==0||v.dir==2) r=(Rectangle){v.p.x-11,v.p.y-20,22,40}; else r=(Rectangle){v.p.x-20,v.p.y-11,40,22};
    DrawRectangleRounded(r,0.25f,5,c);
    if(v.ambulance) DrawRectangle((int)v.p.x-4,(int)v.p.y-3,8,6,RED);
}
static void DrawButton(Rectangle r,const char *label,Color c) { DrawRectangleRounded(r,0.18f,5,c); int tw=MeasureText(label,15); DrawText(label,(int)(r.x+r.width/2-tw/2),(int)(r.y+10),15,WHITE); }
static void Frame(void) {
    float dt=GetFrameTime();
    if(IsKeyPressed(KEY_SPACE)) { automatic=!automatic; phaseTime=0; }
    if(!automatic) { if(IsKeyPressed(KEY_ONE))greenDir=0; if(IsKeyPressed(KEY_TWO))greenDir=1; if(IsKeyPressed(KEY_THREE))greenDir=2; if(IsKeyPressed(KEY_FOUR))greenDir=3; }
    if(IsKeyPressed(KEY_W))AddVehicle(0,false); if(IsKeyPressed(KEY_D))AddVehicle(1,false);
    if(IsKeyPressed(KEY_S))AddVehicle(2,false); if(IsKeyPressed(KEY_A))AddVehicle(3,false);
    if(IsKeyPressed(KEY_E))AddVehicle(GetRandomValue(0,3),true);
    Rectangle bN={15,590,100,42}, bE={125,590,100,42}, bS={235,590,100,42}, bW={345,590,100,42}, bAmb={455,590,125,42}, bMode={590,590,145,42};
    if(Hit(bN))AddVehicle(0,false); if(Hit(bE))AddVehicle(1,false); if(Hit(bS))AddVehicle(2,false); if(Hit(bW))AddVehicle(3,false);
    if(Hit(bAmb))AddVehicle(GetRandomValue(0,3),true); if(Hit(bMode)){automatic=!automatic;phaseTime=0;}
    UpdateWorld(dt);
    ClearBackground((Color){35,125,78,255});
    DrawRectangle(0,270,W,160,(Color){55,55,62,255}); DrawRectangle(420,0,160,H,(Color){55,55,62,255});
    for(int x=0;x<W;x+=70)DrawRectangle(x,348,36,4,GOLD); for(int y=0;y<H;y+=70)DrawRectangle(498,y,4,36,GOLD);
    DrawText("SMART CITY TRAFFIC SIMULATOR",20,18,25,WHITE);
    DrawText(automatic?"AUTOMATIC SIGNALS":"MANUAL SIGNALS",22,55,18,YELLOW);
    DrawText(TextFormat("Vehicles: %d   Total: %d",carCount,totalSpawned),22,82,18,WHITE);
    DrawCircle(450,235,13,greenDir==0?GREEN:RED); DrawCircle(605,300,13,greenDir==1?GREEN:RED);
    DrawCircle(550,465,13,greenDir==2?GREEN:RED); DrawCircle(395,400,13,greenDir==3?GREEN:RED);
    for(int i=0;i<carCount;i++)DrawCar(cars[i]);
    DrawButton(bN,"ADD NORTH",DARKBLUE); DrawButton(bE,"ADD EAST",DARKBLUE); DrawButton(bS,"ADD SOUTH",DARKBLUE);
    DrawButton(bW,"ADD WEST",DARKBLUE); DrawButton(bAmb,"AMBULANCE",MAROON); DrawButton(bMode,"AUTO / MANUAL",DARKGREEN);
    DrawText("Touch buttons or use W/A/S/D, E and SPACE. In manual mode use 1-4.",18,655,15,WHITE);
}
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
static void WebLoop(void) { if(WindowShouldClose()) emscripten_cancel_main_loop(); else { BeginDrawing(); Frame(); EndDrawing(); } }
#endif
int main(void) {
    InitWindow(W,H,"Smart City Traffic Management Simulator"); SetTargetFPS(60);
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(WebLoop,0,1);
#else
    while(!WindowShouldClose()) { BeginDrawing(); Frame(); EndDrawing(); }
    CloseWindow();
#endif
    return 0;
}
