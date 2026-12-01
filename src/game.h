#ifndef GAME_H
#define GAME_H
#include <stdint.h>
#define N 129
#define PI 3.14159265358979323846f
typedef struct { float x,y,vx,vy,angle,fuel; int status,score,level; float throttle; } Game;
extern float terrain[N];
void reset(Game *g,int level,int score);
void step(Game *g,float dt,float rotation,float thrust);
float ground(float x);
#endif
