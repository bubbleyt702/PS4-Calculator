#include <SDL2/SDL.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static void logStage(const char* message){FILE* f=fopen("/data/PS4-Calculator.log","a");if(f){fprintf(f,"%s\n",message);fclose(f);}}
static void stayAlive(){for(;;)SDL_Delay(1000);}

static const int W=1280,H=720;
static const char* keys[28]={"MC","MR","M+","M-","(",")","+/-","%","AC","DEL","/","X","7","8","9","-","4","5","6","+","1","2","3","=","0","00",".","HIST"};
static SDL_Color col(int r,int g,int b){return SDL_Color{(Uint8)r,(Uint8)g,(Uint8)b,255};}
static const unsigned char* glyph(char c){
 static const unsigned char z[7]={0,0,0,0,0,0,0};
 static const unsigned char d[10][7]={{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12}};
 static const unsigned char M[7]={17,27,21,21,17,17,17},H[7]={17,17,17,31,17,17,17},I[7]={14,4,4,4,4,4,14},Y[7]={17,17,10,4,4,4,4},A[7]={14,17,17,31,17,17,17},C[7]={14,17,16,16,16,17,14},D[7]={30,17,17,17,17,17,30},E[7]={31,16,16,30,16,16,31},L[7]={16,16,16,16,16,16,31},P[7]={30,17,17,30,16,16,16},R[7]={30,17,17,30,20,18,17},S[7]={15,16,16,14,1,1,30},X[7]={17,17,10,4,10,17,17},U[7]={17,17,17,17,17,17,14},T[7]={31,4,4,4,4,4,4},O[7]={14,17,17,17,17,17,14};
 static const unsigned char lp[7]={2,4,8,8,8,4,2},rp[7]={8,4,2,2,2,4,8},plus[7]={0,4,4,31,4,4,0},minus[7]={0,0,0,31,0,0,0},slash[7]={1,2,2,4,8,8,16},eq[7]={0,0,31,0,31,0,0},dot[7]={0,0,0,0,0,12,12},pct[7]={17,2,4,8,17,0,0};
 if(c>='0'&&c<='9')return d[c-'0'];
 switch(c){case'M':return M;case'H':return H;case'I':return I;case'Y':return Y;case'(':return lp;case')':return rp;case'A':return A;case'C':return C;case'D':return D;case'E':return E;case'L':return L;case'P':return P;case'R':return R;case'S':return S;case'X':return X;case'U':return U;case'T':return T;case'O':return O;case'+':return plus;case'-':return minus;case'/':return slash;case'=':return eq;case'.':return dot;case'%':return pct;default:return z;}
}
static void drawText(SDL_Renderer*r,const char*s,int x,int y,int scale,SDL_Color c){SDL_SetRenderDrawColor(r,c.r,c.g,c.b,255);for(;*s;s++,x+=6*scale){auto g=glyph(*s);for(int yy=0;yy<7;yy++)for(int xx=0;xx<5;xx++)if(g[yy]&(1<<(4-xx))){SDL_Rect p{x+xx*scale,y+yy*scale,scale,scale};SDL_RenderFillRect(r,&p);}}}
static void box(SDL_Renderer*r,int x,int y,int w,int h,SDL_Color c,bool edge=false){SDL_SetRenderDrawColor(r,c.r,c.g,c.b,255);SDL_Rect q{x,y,w,h};if(edge)SDL_RenderDrawRect(r,&q);else SDL_RenderFillRect(r,&q);}
struct Parser{
 const char*p;bool bad=false;
 void ws(){while(*p==' '||*p=='\t')p++;}
 double expr(){double v=term();for(;;){ws();if(*p=='+'){p++;v+=term();}else if(*p=='-'){p++;v-=term();}else break;}return v;}
 double term(){double v=factor();for(;;){ws();if(*p=='*'||*p=='X'||*p=='x'){p++;v*=factor();}else if(*p=='/'){p++;double q=factor();if(q==0){bad=true;return 0;}v/=q;}else break;}return v;}
 double factor(){ws();if(*p=='+'){p++;return factor();}if(*p=='-'){p++;return -factor();}if(*p=='('){p++;double v=expr();ws();if(*p!=')')bad=true;else p++;return v;}char*e=nullptr;double v=strtod(p,&e);if(e==p){bad=true;return 0;}p=e;return v;}
};
struct Calculator{
 char expression[128]="0",result[64]="0",history[6][160]{};
 int historyCount=0;double memory=0;bool fresh=true,error=false,historyView=false;
 double evaluate(const char*src,bool&ok){Parser p{src,false};double v=p.expr();p.ws();ok=!p.bad&&*p.p==0&&std::isfinite(v);return v;}
 void clear(){strcpy(expression,"0");strcpy(result,"0");fresh=true;error=false;historyView=false;}
 void append(const char*t){if(error)clear();size_t n=strlen(expression),m=strlen(t);if(fresh){if(!strcmp(expression,"0"))expression[0]=0;fresh=false;}if(n+m<sizeof(expression)-1){if(!strcmp(expression,"0")&&t[0]>='0'&&t[0]<='9')expression[0]=0;strcat(expression,t);}}
 void digit(const char*t){if(error)clear();if(fresh){expression[0]=0;fresh=false;}if(strlen(expression)+strlen(t)<sizeof(expression)-1){if(!strcmp(expression,"0"))expression[0]=0;strcat(expression,t);}}
 void decimal(){if(error)clear();if(fresh){strcpy(expression,"0");fresh=false;}int i=(int)strlen(expression)-1;while(i>=0&&((expression[i]>='0'&&expression[i]<='9')||expression[i]=='.'))i--;for(int j=i+1;j<(int)strlen(expression);j++)if(expression[j]=='.')return;append(".");}
 void back(){if(historyView){historyView=false;return;}if(error){clear();return;}size_t n=strlen(expression);if(n>1)expression[n-1]=0;else strcpy(expression,"0");fresh=false;}
 void sign(){if(error)clear();int n=(int)strlen(expression),i=n-1;while(i>=0&&((expression[i]>='0'&&expression[i]<='9')||expression[i]=='.'))i--;if(i==n-1)return;if(i>=0&&expression[i]=='-'&&(i==0||strchr("(+-X*/",expression[i-1]))){memmove(expression+i,expression+i+1,n-i);}else if(n+1<sizeof(expression)){memmove(expression+i+2,expression+i+1,n-i);expression[i+1]='-';}}
 void percent(){bool ok=false;double v=evaluate(expression,ok);if(!ok){error=true;strcpy(result,"ERROR");return;}v/=100.0;snprintf(expression,sizeof(expression),"%.12g",v);snprintf(result,sizeof(result),"%.12g",v);fresh=true;}
 void calculate(){if(historyView){historyView=false;return;}bool ok=false;double v=evaluate(expression,ok);if(!ok){error=true;strcpy(result,"ERROR");return;}char line[160];snprintf(line,sizeof(line),"%s = %.12g",expression,v);for(int i=5;i>0;i--)strcpy(history[i],history[i-1]);strncpy(history[0],line,sizeof(history[0])-1);history[0][sizeof(history[0])-1]=0;if(historyCount<6)historyCount++;snprintf(result,sizeof(result),"%.12g",v);snprintf(expression,sizeof(expression),"%.12g",v);fresh=true;error=false;}
 void press(int i){
 if(i==0){memory=0;return;}if(i==1){snprintf(expression,sizeof(expression),"%.12g",memory);fresh=true;return;}
 if(i==2||i==3){bool ok=false;double v=evaluate(expression,ok);if(ok)memory+=(i==2?v:-v);return;}
 if(i==4){append("(");return;}if(i==5){append(")");return;}if(i==6){sign();return;}if(i==7){percent();return;}
 if(i==8){clear();return;}if(i==9){back();return;}if(i==10){append("/");return;}if(i==11){append("X");return;}
 if(i==15){append("-");return;}if(i==19){append("+");return;}if(i==23){calculate();return;}
 if(i==24){digit("0");return;}if(i==25){digit("00");return;}if(i==26){decimal();return;}if(i==27){historyView=!historyView;return;}
 if(i==12)digit("7");else if(i==13)digit("8");else if(i==14)digit("9");else if(i==16)digit("4");else if(i==17)digit("5");else if(i==18)digit("6");else if(i==20)digit("1");else if(i==21)digit("2");else if(i==22)digit("3");
 }
};
int main(int argc,char**argv){
 (void)argc;(void)argv;logStage("ENTRY");
 if(SDL_Init(SDL_INIT_VIDEO)!=0){logStage("SDL_VIDEO_INIT_FAILED");stayAlive();}
 logStage("SDL_VIDEO_INIT_OK");
 int controllerInit=SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);logStage(controllerInit==0?"SDL_CONTROLLER_INIT_OK":"SDL_CONTROLLER_INIT_FAILED_CONTINUING");
 SDL_GameController* controller=nullptr;
 if(controllerInit==0){int count=SDL_NumJoysticks();for(int i=0;i<count;i++){if(SDL_IsGameController(i)){controller=SDL_GameControllerOpen(i);if(controller){logStage("GAMECONTROLLER_OPEN_OK");break;}}}if(!controller)logStage("NO_GAMECONTROLLER_OPENED");}
 SDL_Joystick* rawJoystick=nullptr;
 SDL_JoystickEventState(SDL_ENABLE);
 SDL_GameControllerEventState(SDL_ENABLE);
 {int count=SDL_NumJoysticks();for(int i=0;i<count;i++){rawJoystick=SDL_JoystickOpen(i);if(rawJoystick){logStage("RAW_JOYSTICK_OPEN_OK");break;}}if(!rawJoystick)logStage("NO_RAW_JOYSTICK_OPENED");}
 SDL_Window*w=SDL_CreateWindow("PS4 Calculator",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_SHOWN);if(!w){logStage("WINDOW_CREATE_FAILED");stayAlive();}
 logStage("WINDOW_CREATE_OK");
 SDL_Renderer*r=SDL_CreateRenderer(w,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);if(!r)r=SDL_CreateRenderer(w,-1,0);if(!r){logStage("RENDERER_CREATE_FAILED");stayAlive();}
 logStage("RENDERER_CREATE_OK");
 SDL_RenderSetLogicalSize(r,W,H);Calculator c;int selected=0;bool run=true;float focusX=72.0f,focusY=312.0f;
 while(run){SDL_Event e;while(SDL_PollEvent(&e)){if(e.type==SDL_QUIT)run=false;if(e.type==SDL_KEYDOWN){auto k=e.key.keysym.sym;if(k==SDLK_ESCAPE)run=false;else if(k==SDLK_LEFT)selected=(selected+27)%28;else if(k==SDLK_RIGHT)selected=(selected+1)%28;else if(k==SDLK_UP)selected=(selected+24)%28;else if(k==SDLK_DOWN)selected=(selected+4)%28;else if(k==SDLK_RETURN||k==SDLK_SPACE)c.press(selected);else if(k>=SDLK_0&&k<=SDLK_9){char n[2]={(char)('0'+k-SDLK_0),0};c.digit(n);}else if(k==SDLK_BACKSPACE)c.back();else if(k==SDLK_PERIOD)c.decimal();else if(k==SDLK_PLUS)c.append("+");else if(k==SDLK_MINUS)c.append("-");else if(k==SDLK_SLASH)c.append("/");}
 if(e.type==SDL_JOYDEVICEADDED&&rawJoystick==nullptr){rawJoystick=SDL_JoystickOpen(e.jdevice.which);if(rawJoystick)logStage("RAW_JOYSTICK_HOTPLUG_OPEN_OK");}
 if(e.type==SDL_JOYDEVICEREMOVED&&rawJoystick&&e.jdevice.which==SDL_JoystickInstanceID(rawJoystick)){SDL_JoystickClose(rawJoystick);rawJoystick=nullptr;logStage("RAW_JOYSTICK_REMOVED");}
 if(e.type==SDL_JOYHATMOTION){if(e.jhat.value&SDL_HAT_LEFT)selected=(selected+27)%28;else if(e.jhat.value&SDL_HAT_RIGHT)selected=(selected+1)%28;else if(e.jhat.value&SDL_HAT_UP)selected=(selected+24)%28;else if(e.jhat.value&SDL_HAT_DOWN)selected=(selected+4)%28;}
 // DS4 raw joystick fallback: explicit button mappings only; never treat every button as confirm.
 if(e.type==SDL_JOYBUTTONDOWN){
   const Uint8 b=e.jbutton.button;
   if(b==1){logStage("RAW_DS4_CROSS_CONFIRM");c.press(selected);}
   else if(b==2){logStage("RAW_DS4_CIRCLE_DELETE");c.back();}
   else if(b==3){logStage("RAW_DS4_TRIANGLE_CLEAR");c.clear();}
   else if(b==9){logStage("RAW_DS4_OPTIONS_EXIT");run=false;}
 }
 if(e.type==SDL_CONTROLLERBUTTONDOWN){if(e.cbutton.button==SDL_CONTROLLER_BUTTON_A){logStage("GAMECONTROLLER_CROSS_CONFIRM");c.press(selected);}else if(e.cbutton.button==SDL_CONTROLLER_BUTTON_B){logStage("GAMECONTROLLER_CIRCLE_DELETE");c.back();}else if(e.cbutton.button==SDL_CONTROLLER_BUTTON_Y){logStage("GAMECONTROLLER_TRIANGLE_CLEAR");c.clear();}else if(e.cbutton.button==SDL_CONTROLLER_BUTTON_START){run=false;}}
 if(e.type==SDL_JOYAXISMOTION&&(e.jaxis.axis==0||e.jaxis.axis==1)){if(e.jaxis.axis==0&&e.jaxis.value < -16000)selected=(selected+27)%28;else if(e.jaxis.axis==0&&e.jaxis.value > 16000)selected=(selected+1)%28;else if(e.jaxis.axis==1&&e.jaxis.value < -16000)selected=(selected+24)%28;else if(e.jaxis.axis==1&&e.jaxis.value > 16000)selected=(selected+4)%28;}
 if(e.type==SDL_CONTROLLERDEVICEADDED&&controller==nullptr){if(SDL_IsGameController(e.cdevice.which)){controller=SDL_GameControllerOpen(e.cdevice.which);if(controller)logStage("GAMECONTROLLER_HOTPLUG_OPEN_OK");}}
 if(e.type==SDL_CONTROLLERDEVICEREMOVED&&controller&&e.cdevice.which==SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller))){SDL_GameControllerClose(controller);controller=nullptr;logStage("GAMECONTROLLER_REMOVED");}
 }
 box(r,0,0,W,H,col(7,11,22));box(r,0,0,W,7,col(35,130,245));drawText(r,"PS4 CALCULATOR",72,34,5,col(238,245,255));drawText(r,"HISTORY + MEMORY",74,82,2,col(105,157,220));
 box(r,72,125,1136,166,col(14,23,42));box(r,72,125,1136,166,col(38,91,155),true);
 drawText(r,c.historyView?"HISTORY":"EXPRESSION",100,145,2,col(103,158,224));
 if(c.historyView){for(int h=0;h<c.historyCount;h++)drawText(r,c.history[h],100,180+h*17,2,col(235,242,252));if(!c.historyCount)drawText(r,"NO HISTORY",100,190,3,col(150,170,200));}
 else{drawText(r,c.expression,100,183,3,col(190,210,238));drawText(r,c.result,100,224,5,c.error?col(255,105,105):col(255,255,255));}
 const int left=72,top=312,bw=272,bh=48,gap=16;for(int i=0;i<28;i++){int row=i/4,cc=i%4,x=left+cc*(bw+gap),y=top+row*(bh+8);bool chosen=i==selected;box(r,x,y,bw,bh,chosen?col(20,93,170):((i<8||i==23||i==27)?col(18,52,91):col(17,28,47)));box(r,x,y,bw,bh,chosen?col(100,174,245):col(37,65,99),true);int scale=strlen(keys[i])>2?2:3;int tw=(int)strlen(keys[i])*6*scale;drawText(r,keys[i],x+(bw-tw)/2,y+(bh-7*scale)/2,scale,col(245,249,255));}
 drawText(r,"X SELECT   O DELETE   TRIANGLE CLEAR   OPTIONS EXIT",72,704,2,col(90,130,185));
float tx=72.0f+(selected%4)*(272+16),ty=312.0f+(selected/4)*(48+8);focusX+=(tx-focusX)*0.28f;focusY+=(ty-focusY)*0.28f;box(r,(int)focusX,(int)focusY,272,48,col(125,190,255),true);SDL_RenderPresent(r);SDL_Delay(12);}
 logStage("UI_LOOP_EXITED");if(rawJoystick)SDL_JoystickClose(rawJoystick);if(controller)SDL_GameControllerClose(controller);SDL_DestroyRenderer(r);SDL_DestroyWindow(w);SDL_Quit();logStage("SDL_CLEANUP_DONE");stayAlive();
}