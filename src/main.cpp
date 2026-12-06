#include <SDL2/SDL.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static void logStage(const char* message){FILE* f=fopen("/data/PS4-Calculator.log","a");if(f){fprintf(f,"%s\n",message);fclose(f);}}
static void stayAlive(){for(;;)SDL_Delay(1000);}

static const int W=1280,H=720;
static const char* keys[20]={"AC","DEL","/","X","7","8","9","-","4","5","6","+","1","2","3","=","0","00",".","%"};
static SDL_Color col(int r,int g,int b){return SDL_Color{(Uint8)r,(Uint8)g,(Uint8)b,255};}
static const unsigned char* glyph(char c){
 static const unsigned char z[7]={0,0,0,0,0,0,0};
 static const unsigned char d[10][7]={{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12}};
 static const unsigned char A[7]={14,17,17,31,17,17,17},C[7]={14,17,16,16,16,17,14},D[7]={30,17,17,17,17,17,30},E[7]={31,16,16,30,16,16,31},L[7]={16,16,16,16,16,16,31},P[7]={30,17,17,30,16,16,16},R[7]={30,17,17,30,20,18,17},S[7]={15,16,16,14,1,1,30},X[7]={17,17,10,4,10,17,17},U[7]={17,17,17,17,17,17,14},T[7]={31,4,4,4,4,4,4},O[7]={14,17,17,17,17,17,14};
 static const unsigned char plus[7]={0,4,4,31,4,4,0},minus[7]={0,0,0,31,0,0,0},slash[7]={1,2,2,4,8,8,16},eq[7]={0,0,31,0,31,0,0},dot[7]={0,0,0,0,0,12,12},pct[7]={17,2,4,8,17,0,0};
 if(c>='0'&&c<='9')return d[c-'0'];
 switch(c){case'A':return A;case'C':return C;case'D':return D;case'E':return E;case'L':return L;case'P':return P;case'R':return R;case'S':return S;case'X':return X;case'U':return U;case'T':return T;case'O':return O;case'+':return plus;case'-':return minus;case'/':return slash;case'=':return eq;case'.':return dot;case'%':return pct;default:return z;}
}
static void drawText(SDL_Renderer*r,const char*s,int x,int y,int scale,SDL_Color c){SDL_SetRenderDrawColor(r,c.r,c.g,c.b,255);for(;*s;s++,x+=6*scale){auto g=glyph(*s);for(int yy=0;yy<7;yy++)for(int xx=0;xx<5;xx++)if(g[yy]&(1<<(4-xx))){SDL_Rect p{x+xx*scale,y+yy*scale,scale,scale};SDL_RenderFillRect(r,&p);}}}
static void box(SDL_Renderer*r,int x,int y,int w,int h,SDL_Color c,bool edge=false){SDL_SetRenderDrawColor(r,c.r,c.g,c.b,255);SDL_Rect q{x,y,w,h};if(edge)SDL_RenderDrawRect(r,&q);else SDL_RenderFillRect(r,&q);}
struct Calculator{
 char display[64]="0";double saved=0;char op=0;bool fresh=true,error=false;
 void clear(){strcpy(display,"0");saved=0;op=0;fresh=true;error=false;}
 double val(){return atof(display);}
 void digit(const char*s){if(error)clear();if(fresh){strcpy(display,"0");fresh=false;}if(!strcmp(s,"00")){if(strcmp(display,"0")&&strlen(display)<18)strcat(display,"00");return;}if(!strcmp(display,"0"))strcpy(display,s);else if(strlen(display)<18)strcat(display,s);}
 void decimal(){if(error)clear();if(fresh){strcpy(display,"0");fresh=false;}if(!strchr(display,'.'))strcat(display,".");}
 void back(){if(error){clear();return;}if(fresh){strcpy(display,"0");fresh=false;return;}size_t n=strlen(display);if(n<=1)strcpy(display,"0");else display[n-1]=0;}
 void calc(){if(!op||error)return;double b=val(),v=saved;if(op=='+')v+=b;else if(op=='-')v-=b;else if(op=='X')v*=b;else if(op=='/'&&b!=0)v/=b;else if(op=='/') {error=true;strcpy(display,"ERROR");op=0;return;}if(!std::isfinite(v)){error=true;strcpy(display,"ERROR");op=0;return;}snprintf(display,sizeof(display),"%.10g",v);op=0;fresh=true;}
 void oper(char o){if(error)return;if(op&&!fresh)calc();saved=val();op=o;fresh=true;}
 void press(int i){if(i==0){clear();return;}if(i==1){back();return;}if(i==2){oper('/');return;}if(i==3){oper('X');return;}if(i==7){oper('-');return;}if(i==11){oper('+');return;}if(i==15){calc();return;}if(i==18){decimal();return;}if(i==19){if(!error){snprintf(display,sizeof(display),"%.10g",val()/100.0);fresh=true;}return;}digit(keys[i]);}
};
int main(int argc,char**argv){
 (void)argc;(void)argv;logStage("ENTRY");
 if(SDL_Init(SDL_INIT_VIDEO)!=0){logStage("SDL_VIDEO_INIT_FAILED");stayAlive();}
 logStage("SDL_VIDEO_INIT_OK");
 int controllerInit=SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);logStage(controllerInit==0?"SDL_CONTROLLER_INIT_OK":"SDL_CONTROLLER_INIT_FAILED_CONTINUING");
 SDL_Window*w=SDL_CreateWindow("PS4 Calculator",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_SHOWN);if(!w){logStage("WINDOW_CREATE_FAILED");stayAlive();}
 logStage("WINDOW_CREATE_OK");
 SDL_Renderer*r=SDL_CreateRenderer(w,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);if(!r)r=SDL_CreateRenderer(w,-1,0);if(!r){logStage("RENDERER_CREATE_FAILED");stayAlive();}
 logStage("RENDERER_CREATE_OK");
 SDL_RenderSetLogicalSize(r,W,H);Calculator c;int selected=0;bool run=true;
 while(run){SDL_Event e;while(SDL_PollEvent(&e)){if(e.type==SDL_QUIT)run=false;if(e.type==SDL_KEYDOWN){auto k=e.key.keysym.sym;if(k==SDLK_ESCAPE)run=false;else if(k==SDLK_LEFT)selected=(selected+19)%20;else if(k==SDLK_RIGHT)selected=(selected+1)%20;else if(k==SDLK_UP)selected=(selected+16)%20;else if(k==SDLK_DOWN)selected=(selected+4)%20;else if(k==SDLK_RETURN||k==SDLK_SPACE)c.press(selected);else if(k>=SDLK_0&&k<=SDLK_9){char n[2]={(char)('0'+k-SDLK_0),0};c.digit(n);}else if(k==SDLK_BACKSPACE)c.back();else if(k==SDLK_PERIOD)c.decimal();else if(k==SDLK_PLUS)c.oper('+');else if(k==SDLK_MINUS)c.oper('-');else if(k==SDLK_SLASH)c.oper('/');}
 if(e.type==SDL_CONTROLLERBUTTONDOWN){switch(e.cbutton.button){case SDL_CONTROLLER_BUTTON_DPAD_LEFT:selected=(selected+19)%20;break;case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:selected=(selected+1)%20;break;case SDL_CONTROLLER_BUTTON_DPAD_UP:selected=(selected+16)%20;break;case SDL_CONTROLLER_BUTTON_DPAD_DOWN:selected=(selected+4)%20;break;case SDL_CONTROLLER_BUTTON_A:c.press(selected);break;case SDL_CONTROLLER_BUTTON_B:c.back();break;case SDL_CONTROLLER_BUTTON_Y:c.clear();break;case SDL_CONTROLLER_BUTTON_START:run=false;break;}}}
 box(r,0,0,W,H,col(8,12,24));box(r,0,0,W,8,col(0,112,255));drawText(r,"PS4 CALCULATOR",72,42,5,col(240,246,255));drawText(r,"VERSION 1.0",74,91,2,col(95,153,230));
 box(r,72,145,1136,150,col(15,24,44));box(r,72,145,1136,150,col(28,104,220),true);drawText(r,c.display,108,210,7,c.error?col(255,100,100):col(255,255,255));if(c.op){char o[2]={c.op,0};drawText(r,o,1080,205,5,col(70,160,255));}
 const int left=72,top=320,bw=272,bh=66,gap=16;for(int i=0;i<20;i++){int row=i/4,cc=i%4,x=left+cc*(bw+gap),y=top+row*(bh+10);bool chosen=i==selected;box(r,x,y,bw,bh,chosen?col(20,105,220):((i<4||i==15)?col(18,68,130):col(20,30,51)));box(r,x,y,bw,bh,chosen?col(120,190,255):col(38,70,112),true);int scale=strlen(keys[i])>1?3:5;int tw=(int)strlen(keys[i])*6*scale;drawText(r,keys[i],x+(bw-tw)/2,y+(bh-7*scale)/2,scale,col(245,249,255));}
 drawText(r,"X SELECT   O DELETE   TRIANGLE CLEAR   OPTIONS EXIT",72,680,2,col(90,130,185));SDL_RenderPresent(r);SDL_Delay(12);}
 logStage("UI_LOOP_EXITED");SDL_DestroyRenderer(r);SDL_DestroyWindow(w);SDL_Quit();logStage("SDL_CLEANUP_DONE");stayAlive();
}