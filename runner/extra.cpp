// Lo que anade el port: un menu de opciones (SELECT + START) y el contador de FPS. Se guarda en opciones_port.ini.
#include "extra.h"
#include "gfx.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <set>
using namespace plat;
void letra(double x,double y,const std::string& s,double esc,uint32_t col,double alfa,int hal); double letraAncho(const std::string& s,double esc);
std::string leeJuego(const std::string& n,bool& ok); bool escribeJuego(const std::string& n,const std::string& t);
namespace extra {
static const char* ARCH="opciones_port.ini"; static const int OPC=4;
static int panel=1,verFps=0,rapido=1;   // panel: gatillos tactiles, 0 no 1 trasero arriba 2 trasero entero 3 delante
static bool noGuarda=false,abierto=false,suelta=false; static int cur=0; static uint32_t ult=0; static double msM=16.7;

static void guarda(){ if(noGuarda) return; char b[80]; snprintf(b,80,"panel=%d\nfps=%d\nrapido=%d\n",panel,verFps,rapido); if(!escribeJuego(ARCH,b)) registro("[extra] no pude guardar %s\n",ARCH); }
void iniciar(bool prueba){ noGuarda=prueba; bool ok; std::string t=leeJuego(ARCH,ok); if(!ok) t=leeJuego("mods.ini",ok); // nombre de las primeras versiones
    if(ok) for(size_t p=0;p<t.size();){ size_t f=t.find('\n',p); if(f==std::string::npos) f=t.size(); std::string x=t.substr(p,f-p); p=f+1; size_t q=x.find('='); if(q==std::string::npos) continue; std::string k=x.substr(0,q); int v=atoi(x.c_str()+q+1); if(k=="panel"&&v>=0&&v<4) panel=v; if(k=="fps") verFps=v==1; if(k=="rapido") rapido=v==1; }
    ponTactil(panel); registro("[extra] fps %d, gatillos tactiles %d, dibujo a la mitad %d\n",verFps,panel,rapido); }
bool mitad(){ return rapido; }
// Logros de Steam: el juego puede pedirlos; aqui solo se recuerdan mientras esta abierto
static std::set<std::string> ganados; bool logro(const std::string& id){ return ganados.count(id)>0; } void gana(const std::string& id){ ganados.insert(id); }

static void toca(int o,int d){ if(o==0) verFps=!verFps; if(o==1) panel=(panel+(d<0?3:1))%4; if(o==2) rapido=!rapido; if(o==3){ if(d==0) abierto=false; return; } ponTactil(panel); guarda(); }
bool paso(Mando& m,double ms){ msM+=(std::min(ms,200.)-msM)*.05;
    if(!abierto){ if(suelta){ if(m.b){ m.b=m.pulsado=0; m.mb=0; return false; } suelta=false; } if((m.b&SELECT)&&(m.b&START)&&(m.pulsado&(SELECT|START))){ abierto=true; cur=0; m.pulsado=0; ult=m.b; return true; } return false; }
    uint32_t p=m.b&~ult; ult=m.b; if(p&ARR) cur=(cur+OPC-1)%OPC; if(p&ABA) cur=(cur+1)%OPC; if(p&IZQ) toca(cur,-1); if(p&DER) toca(cur,1); if(p&CRUZ) toca(cur,0); if((p&CIRC)||((p&(SELECT|START))&&(m.b&SELECT)&&(m.b&START))) abierto=false;
    if(!abierto) suelta=true; m.b=m.pulsado=0; m.mb=0; return true; }

static void caja(float x,float y,float w,float h,uint32_t c,int al){ uint8_t r=c&255,g=c>>8&255,b=c>>16&255,a=(uint8_t)al; gfx::V v[6]={{x,y,0,0,0,r,g,b,a},{x+w,y,0,1,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y,0,0,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y+h,0,0,1,r,g,b,a}}; gfx::tri(-1,v,6); }
static const uint32_t ORO=0x40a0ff,CLARO=0xe0f0f0,GRIS=0x808a88;   // color en BGR, como GameMaker
void dibuja(){ if(!abierto&&!verFps) return; using namespace gfx; vaciar(); shader(-1); tocado(); E=Estado(); tocado(); float id[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; matriz(2,id); orto(0,0,960,544);
    if(verFps){ char b[40]; snprintf(b,40,"%.0f FPS",msM>0?1000/msM:0); caja(4,4,(float)letraAncho(b,2)+16,30,0,170); letra(12,-3,b,2,CLARO,1,0); }
    if(abierto){ static const char* P[]={"apagados","panel trasero, arriba","panel trasero entero","pantalla"}; caja(0,0,960,544,0,150); caja(90,110,780,324,0x5f6b52,255); caja(93,113,774,318,0x100d0a,245); letra(480,124,"OPCIONES DEL PORT",3,ORO,1,1);
        std::string T[OPC]={std::string("Mostrar FPS: ")+(verFps?"sí":"no"),std::string("Gatillos táctiles: ")+P[panel],std::string("Dibujo a la mitad: ")+(rapido?"sí":"no"),"Volver al juego"};
        const char* A[OPC]={"Cuadros por segundo, arriba a la izquierda","Hacen de L2 y R2","Si no llega a 60, pinta 30 y el juego no va lento","SELECT + START también cierra este menú"};
        for(int i=0;i<OPC;i++){ float y=184.f+i*40; if(i==cur) caja(112,y+10,736,33,0x2a3a30,255); letra(136,y,T[i],3,i==cur?ORO:CLARO,1,0); } letra(480,364,A[cur],2,GRIS,1,1); letra(480,396,"Izq. / der.: cambiar    Cruz: elegir    Círculo: volver",2,GRIS,1,1); }
    vaciar(); tocado(); }
}
