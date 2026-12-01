#ifdef NDEBUG
#undef NDEBUG
#endif
#include "game.h"
#include <assert.h>
#include <math.h>
int main(void){Game g;reset(&g,1,0);float y=g.y;step(&g,.01f,0,0);assert(g.y<y);assert(g.fuel==100);step(&g,.01f,0,1);assert(g.fuel<100);g.x=400;g.y=100.01f;g.vx=0;g.vy=-2;g.angle=0;step(&g,.01f,0,0);assert(g.status==1);reset(&g,1,0);g.x=400;g.y=100.01f;g.vy=-40;step(&g,.01f,0,0);assert(g.status==2);return 0;}
