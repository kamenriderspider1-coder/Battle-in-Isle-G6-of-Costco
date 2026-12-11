#include <switch.h>
#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>

#define SW 1280
#define SH 720
typedef struct { float x,y,z; } Vec3;
typedef struct { float x,z,w,d,h; SDL_Color color; } Building;
static SDL_Window *win; static SDL_Renderer *ren; static SDL_GameController *pad;
static Vec3 player={0,0,0}, car={2,0,4};
static float yaw=0, speed=0, pitch=0, focal=650;
static bool driving=false, running=true;
static int cash=250, energy=100, gameMinutes=480, landmark=0;
static char status[96]="Welcome to NorthVegasRoam!";
static const Building buildings[]={
 {-17,24,12,15,7,{190,174,145,255}},{17,30,13,15,7,{203,190,163,255}},
 {-20,53,14,17,8,{194,179,151,255}},{20,57,13,17,8,{202,187,158,255}},
 {-24,91,25,29,10,{192,181,157,255}},{24,94,19,24,9,{177,184,178,255}},
 {-18,132,14,18,8,{195,180,153,255}},{19,139,16,19,8,{189,176,151,255}},
 {0,190,54,40,13,{196,184,160,255}}
};
static Vec3 cam, forward, right;
static Vec3 add(Vec3 a,Vec3 b){return (Vec3){a.x+b.x,a.y+b.y,a.z+b.z};}
static Vec3 sub(Vec3 a,Vec3 b){return (Vec3){a.x-b.x,a.y-b.y,a.z-b.z};}
static float dot(Vec3 a,Vec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static float dist2(Vec3 a,Vec3 b){Vec3 d=sub(a,b);return dot(d,d);}
static bool project(Vec3 v,SDL_FPoint *p){
 Vec3 r=sub(v,cam);float z=dot(r,forward);if(z<.35f)return false;
 float x=dot(r,right),y=r.y*cosf(pitch)-z*sinf(pitch);
 p->x=SW*.5f+x*focal/z;p->y=SH*.52f-y*focal/z;return true;
}
static void polygon(Vec3 a,Vec3 b,Vec3 c,Vec3 d,SDL_Color color){
 SDL_FPoint p[4];if(!project(a,&p[0])||!project(b,&p[1])||!project(c,&p[2])||!project(d,&p[3]))return;
 SDL_Vertex v[6];int ix[6]={0,1,2,0,2,3};
 for(int i=0;i<6;i++){v[i].position=p[ix[i]];v[i].color=color;v[i].tex_coord=(SDL_FPoint){0,0};}
 SDL_RenderGeometry(ren,NULL,v,6,NULL,0);
}
static void box(Vec3 c,float w,float h,float d,SDL_Color col){
 float x=c.x,y=c.y,z=c.z;Vec3 p[8]={
 {x-w/2,y,z-d/2},{x+w/2,y,z-d/2},{x+w/2,y+h,z-d/2},{x-w/2,y+h,z-d/2},
 {x-w/2,y,z+d/2},{x+w/2,y,z+d/2},{x+w/2,y+h,z+d/2},{x-w/2,y+h,z+d/2}};
 const int f[6][4]={{0,1,2,3},{5,4,7,6},{4,0,3,7},{1,5,6,2},{3,2,6,7},{4,5,1,0}};
 const float shade[6]={.72f,.9f,.78f,.66f,1.08f,.58f};
 for(int i=0;i<6;i++){float s=shade[i];SDL_Color q={(Uint8)fminf(255,col.r*s),(Uint8)fminf(255,col.g*s),(Uint8)fminf(255,col.b*s),255};polygon(p[f[i][0]],p[f[i][1]],p[f[i][2]],p[f[i][3]],q);}
}
static void camera(void){
 Vec3 focus=driving?car:player;Vec3 f={sinf(yaw),0,cosf(yaw)};
 cam=(Vec3){focus.x-f.x*8,focus.y+5,focus.z-f.z*8};
 Vec3 target=add(focus,(Vec3){0,1.15f,0}),delta=sub(target,cam);
 pitch=atan2f(delta.y,sqrtf(delta.x*delta.x+delta.z*delta.z));
 forward=(Vec3){f.x*cosf(pitch),sinf(pitch),f.z*cosf(pitch)};
 right=(Vec3){cosf(yaw),0,-sinf(yaw)};
}
static void scene(void){
 SDL_SetRenderDrawColor(ren,118,174,207,255);SDL_RenderClear(ren);
 polygon((Vec3){-250,-.12f,-250},(Vec3){250,-.12f,-250},(Vec3){250,-.12f,300},(Vec3){-250,-.12f,300},(SDL_Color){179,157,119,255});
 polygon((Vec3){-8,.01f,-250},(Vec3){8,.01f,-250},(Vec3){8,.01f,300},(Vec3){-8,.01f,300},(SDL_Color){58,62,65,255});
 polygon((Vec3){-10,.02f,-250},(Vec3){-8,.02f,-250},(Vec3){-8,.02f,300},(Vec3){-10,.02f,300},(SDL_Color){183,177,163,255});
 polygon((Vec3){8,.02f,-250},(Vec3){10,.02f,-250},(Vec3){10,.02f,300},(Vec3){8,.02f,300},(SDL_Color){183,177,163,255});
 for(int z=-220;z<300;z+=14)polygon((Vec3){-.12f,.035f,z},(Vec3){.12f,.035f,z},(Vec3){.12f,.035f,z+7},(Vec3){-.12f,.035f,z+7},(SDL_Color){225,211,159,255});
 for(int z=38;z<230;z+=62)polygon((Vec3){-70,.015f,z-3},(Vec3){70,.015f,z-3},(Vec3){70,.015f,z+3},(Vec3){-70,.015f,z+3},(SDL_Color){65,68,69,255});
 for(unsigned i=0;i<sizeof(buildings)/sizeof(buildings[0]);i++){
  Building b=buildings[i];box((Vec3){b.x,b.y,b.z},b.w,b.h,b.d,b.color);
  box((Vec3){b.x,b.h*.38f,b.z+b.d*.505f},b.w*.78f,b.h*.28f,.16f,(SDL_Color){76,119,139,255});
  box((Vec3){b.x,b.h+.18f,b.z},b.w+.5f,.35f,b.d+.5f,(SDL_Color){139,119,96,255});
 }
 for(int z=14;z<220;z+=19)for(int side=-1;side<=1;side+=2){
  float x=side*(13.0f+(float)((z*7)%9));
  box((Vec3){x,.35f,(float)z},.45f,.7f,.45f,(SDL_Color){107,119,72,255});
  box((Vec3){x,.95f,(float)z},1.45f,1.25f,1.45f,(SDL_Color){76,111,62,255});
 }
 box((Vec3){-10,2,48},.16f,4,.16f,(SDL_Color){95,95,91,255});
 box((Vec3){-10,4,48},2.2f,1.2f,.18f,(SDL_Color){47,105,78,255});
 box((Vec3){10,2,185},.16f,4,.16f,(SDL_Color){95,95,91,255});
 box((Vec3){10,4,185},3.2f,1.2f,.18f,(SDL_Color){183,47,44,255});
 if(!driving)box((Vec3){player.x,.05f,player.z},.65f,1.65f,.55f,(SDL_Color){43,91,151,255});
 box((Vec3){car.x,.35f,car.z},2.05f,.72f,4.15f,(SDL_Color){105,55,156,255});
 box((Vec3){car.x,.91f,car.z-.25f},1.58f,.62f,1.95f,(SDL_Color){46,65,76,255});
 box((Vec3){car.x,.15f,car.z-1.82f},1.75f,.22f,.16f,(SDL_Color){225,221,193,255});
 box((Vec3){car.x,.15f,car.z+1.82f},1.75f,.22f,.16f,(SDL_Color){184,48,48,255});
 for(int s=-1;s<=1;s+=2)for(int e=-1;e<=1;e+=2)box((Vec3){car.x+s*1.02f,.28f,car.z+e*1.28f},.18f,.52f,.72f,(SDL_Color){27,29,32,255});
}
static void digit(int n,int x,int y){
 static const unsigned char b[10][5]={{7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},{7,4,7,1,7},{7,4,7,5,7},{7,1,1,1,1},{7,5,7,5,7},{7,5,7,1,7}};
 if(n<0||n>9)return;for(int r=0;r<5;r++)for(int c=0;c<3;c++)if(b[n][r]&(1<<(2-c))){SDL_Rect q={x+c*3,y+r*3,2,2};SDL_RenderFillRect(ren,&q);}
}
static void hud(void){
 SDL_SetRenderDrawBlendMode(ren,SDL_BLENDMODE_BLEND);
 SDL_SetRenderDrawColor(ren,12,17,23,220);SDL_Rect p={18,18,470,108};SDL_RenderFillRect(ren,&p);
 SDL_SetRenderDrawColor(ren,231,229,218,255);SDL_Rect line={32,36,300,3};SDL_RenderFillRect(ren,&line);
 SDL_SetRenderDrawColor(ren,60,66,69,255);SDL_Rect eb={32,55,160,9};SDL_RenderFillRect(ren,&eb);
 SDL_SetRenderDrawColor(ren,105,190,119,255);SDL_Rect ef={32,55,energy*160/100,9};SDL_RenderFillRect(ren,&ef);
 char n[24];snprintf(n,sizeof(n),"%d",cash);for(unsigned i=0;n[i];i++)digit(n[i]-'0',360+(int)i*12,55);
 snprintf(n,sizeof(n),"%02d",gameMinutes/60);digit(n[0]-'0',32,82);digit(n[1]-'0',44,82);
 snprintf(n,sizeof(n),"%02d",gameMinutes%60);digit(n[0]-'0',68,82);digit(n[1]-'0',80,82);
 SDL_SetRenderDrawColor(ren,12,17,23,220);SDL_Rect bottom={18,SH-58,660,40};SDL_RenderFillRect(ren,&bottom);
 SDL_SetRenderDrawColor(ren,112,184,211,255);SDL_Rect marker={35,SH-43,9,9};SDL_RenderFillRect(ren,&marker);
 for(int i=0;i<6;i++){SDL_SetRenderDrawColor(ren,i==landmark?231:105,i==landmark?189:120,i==landmark?96:132,255);SDL_Rect t={62+i*20,SH-43,11,9};SDL_RenderFillRect(ren,&t);}
 SDL_SetRenderDrawColor(ren,12,17,23,220);SDL_Rect info={720,SH-58,540,40};SDL_RenderFillRect(ren,&info);
 SDL_SetRenderDrawColor(ren,220,220,214,255);
 SDL_RenderPresent(ren);
}
static void updateLandmark(void){
 float z=driving?car.z:player.z;
 landmark=z<20?0:z<50?1:z<85?2:z<125?3:z<170?4:5;
}
static void interact(void){
 if(landmark==0){energy=100;cash+=5;snprintf(status,sizeof(status),"Rested at home. Daily allowance +$5.");}
 else if(landmark==1||landmark==2){if(cash>=25){cash-=25;snprintf(status,sizeof(status),"Purchased supplies for $25.");}else snprintf(status,sizeof(status),"Not enough cash.");}
 else if(landmark==3)snprintf(status,sizeof(status),"CarMax showroom reached.");
 else if(landmark==4)snprintf(status,sizeof(status),"MountainView community campus reached.");
 else snprintf(status,sizeof(status),"Lone Mountain park area reached.");
}
int main(int argc,char **argv){
 (void)argc;(void)argv;romfsInit();
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|SDL_INIT_EVENTS)!=0)return 1;
 win=SDL_CreateWindow("NorthVegasRoam",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,SW,SH,SDL_WINDOW_SHOWN);
 if(!win)return 2;
 ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
 if(!ren)ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_SOFTWARE);
 if(SDL_NumJoysticks()>0&&SDL_IsGameController(0))pad=SDL_GameControllerOpen(0);
 Uint32 last=SDL_GetTicks();
 while(running){
  Uint32 now=SDL_GetTicks();float dt=(now-last)/1000.0f;last=now;if(dt>.05f)dt=.05f;
  SDL_Event e;while(SDL_PollEvent(&e)){
   if(e.type==SDL_QUIT)running=false;
   if(e.type==SDL_CONTROLLERBUTTONDOWN){
    if(e.cbutton.button==SDL_CONTROLLER_BUTTON_START)running=false;
    if(e.cbutton.button==SDL_CONTROLLER_BUTTON_A){
     if(!driving&&dist2(player,car)<16){driving=true;snprintf(status,sizeof(status),"Entered your purple Roadster.");}
     else if(driving){driving=false;player=(Vec3){car.x+2,0,car.z};speed=0;snprintf(status,sizeof(status),"Exited the Roadster.");}
    }
    if(e.cbutton.button==SDL_CONTROLLER_BUTTON_X)interact();
    if(e.cbutton.button==SDL_CONTROLLER_BUTTON_Y){cash+=10;snprintf(status,sizeof(status),"Phone check-in bonus +$10.");}
    if(e.cbutton.button==SDL_CONTROLLER_BUTTON_DPAD_LEFT)yaw-=.22f;
    if(e.cbutton.button==SDL_CONTROLLER_BUTTON_DPAD_RIGHT)yaw+=.22f;
   }
  }
  const Uint8 *k=SDL_GetKeyboardState(NULL);float ax=0,ay=0;
  if(pad){ax=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTX)/32767.0f;ay=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTY)/32767.0f;}
  if(k[SDL_SCANCODE_LEFT])ax=-1;if(k[SDL_SCANCODE_RIGHT])ax=1;
  if(k[SDL_SCANCODE_UP])ay=-1;if(k[SDL_SCANCODE_DOWN])ay=1;
  if(k[SDL_SCANCODE_ESCAPE])running=false;
  if(k[SDL_SCANCODE_E]&&!driving)interact();
  if(k[SDL_SCANCODE_V]&&dist2(player,car)<16){driving=!driving;snprintf(status,sizeof(status),driving?"Entered Roadster.":"Exited Roadster.");}
  if(driving){
   speed+=(-ay*18-speed*1.2f)*dt;if(speed>24)speed=24;if(speed< -8)speed=-8;
   yaw+=ax*dt*(.8f+fabsf(speed)*.055f);car.x+=sinf(yaw)*speed*dt;car.z+=cosf(yaw)*speed*dt;
   if(fabsf(car.x)>42){car.x=car.x>0?42:-42;speed=0;}if(car.z< -15)car.z=-15;if(car.z>245)car.z=245;player=car;
  }else{
   float m=sqrtf(ax*ax+ay*ay);if(m>1){ax/=m;ay/=m;}float step=5*dt;
   player.x+=(cosf(yaw)*ax-sinf(yaw)*ay)*step;player.z+=(-sinf(yaw)*ax-cosf(yaw)*ay)*step;
   if(player.x>45)player.x=45;if(player.x< -45)player.x=-45;if(player.z>245)player.z=245;if(player.z< -15)player.z=-15;
   if(m>.1f){if(energy>0)energy--;gameMinutes++;}
  }
  updateLandmark();camera();scene();hud();SDL_Delay(1);
 }
 if(pad)SDL_GameControllerClose(pad);SDL_DestroyRenderer(ren);SDL_DestroyWindow(win);SDL_Quit();romfsExit();return 0;
}
