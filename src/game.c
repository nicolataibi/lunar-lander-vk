#include "game.h"
#include <math.h>
#include <stdlib.h>
float terrain[N];
float ground(float x){float t=fmaxf(0,fminf(127.999f,x/10));int i=(int)t;return terrain[i]+(terrain[i+1]-terrain[i])*(t-i);}
void reset(Game *g,int level,int score){
 *g=(Game){.x=160,.y=650,.vx=12,.vy=-8,.fuel=100,.level=level,.score=score};
 for(int i=0;i<N;i++) terrain[i]=85+35*sinf(i*.19f+level)+23*sinf(i*.43f)+12*sinf(i*1.3f+level);
 for(int i=36;i<=44;i++)terrain[i]=85;
 for(int i=80;i<=85;i++)terrain[i]=105;
 for(int i=110;i<=114;i++)terrain[i]=75;
}
void step(Game *g,float dt,float rotation,float thrust){
 if(g->status)return;
 g->angle=remainderf(g->angle+rotation*1.8f*dt,2*PI);
 g->throttle=fminf(fmaxf(thrust,0),fminf(1,g->fuel/(9*dt)));
 g->fuel=fmaxf(0,g->fuel-g->throttle*9*dt);
 g->vx+=sinf(g->angle)*g->throttle*48*dt;
 g->vy+=(cosf(g->angle)*g->throttle*48-16.2f)*dt;
 g->x+=g->vx*dt;g->y+=g->vy*dt;
 if(g->x<16||g->x>1264||g->y>850){g->status=2;g->throttle=0;return;}
 float c=cosf(g->angle),s=sinf(g->angle);float local[8][2]={{-16,-15},{16,-15},{-8,-15},{8,-15},{-10,8},{10,8},{-5,15},{5,15}};
 int hit=0;for(int i=0;i<8;i++){float x=g->x+local[i][0]*c+local[i][1]*s;float y=g->y+-local[i][0]*s+local[i][1]*c; if(y<=ground(x))hit=1;}
 /* Positive angle tilts thrust right: collision uses matching clockwise rotation below. */
 if(hit){int mult=0;if(g->x>=376&&g->x<=424)mult=1;if(g->x>=816&&g->x<=834)mult=2;if(g->x>=1116&&g->x<=1124)mult=5;
 if(mult&&fabsf(g->angle)<.15f&&fabsf(g->vx)<8&&g->vy>=-12&&g->vy<=0){g->status=1;g->score+=100*mult+(int)g->fuel;g->y=ground(g->x)+15;g->angle=0;g->vx=0;g->vy=0;}else g->status=2;g->throttle=0;}
}
