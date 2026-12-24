// Atajos: versiones nativas de los scripts del juego que mas tiempo gastan. Cada una hace lo mismo que el original en el
// caso corriente; si ve algo raro devuelve false y se ejecuta el codigo original del juego. RM_SIN_ATAJOS=1 los apaga.
#include "vm.h"
#include "../comun/plat.h"
#include <cstdlib>
#include <cstring>
#define ID(x) static const int i_##x=R.id(#x)
static Val* m(Obj* o,int n){ int i=o->v.pos(n); return i<0?nullptr:&o->v.e[i].second; }
#define A(i) a[(i)*dir]
static inline bool und(const Val& v){ return v.t==T_IND||v.t==T_NDEF; } // "undefined" se guarda de las dos formas
static inline void pon(Obj* o,int n,Val v){ o->v[n]=std::move(v); }
// Un dato suelto de sv_st.db: el original lee el archivo entero, lo pasa a una tabla de 9999 casillas y la tira
bool celdaArchivo(const std::string& n,double pos,double& v,bool pon); // fn.cpp
static bool svNombre(std::string& s){ ID(directory_name); Val* d=R.global.obj()?m(R.global.obj(),i_directory_name):nullptr; if(!d||d->t!=T_STR) return false; s=d->s()+"\\sv_st.db"; return true; }
static bool svLee(const Val& yo,Val* a,int n,int dir,Val& r){ Obj* o=yo.obj(); if(!o) return false; std::string s; double v; if(n<1||!A(0).esNum()||!svNombre(s)||!celdaArchivo(s,A(0).num(),v,false)) return false; ID(filename); ID(val_return); pon(o,i_filename,Val(s)); r=Val(v); pon(o,i_val_return,r); return true; }
static bool svPone(const Val& yo,Val* a,int n,int dir,Val& r){ Obj* o=yo.obj(); if(!o) return false; std::string s; if(n<2||!A(0).esNum()||!A(1).esNum()||!svNombre(s)) return false; double v=A(1).num(); if(!celdaArchivo(s,A(0).num(),v,true)) return false; ID(filename); pon(o,i_filename,Val(s)); r=Val(); return true; }
bool atajoForma(const Val& yo,Val* a,int n,int dir,Val& r); // dib.cpp
void ponAtajos(){ R.ataj.assign(R.D.cod.size(),nullptr); if(getenv("RM_SIN_ATAJOS")) return; int h=0; static const struct{ const char* n; Atajo f; } T[]={
    {"gml_Object_object95_Draw_76",atajoForma},{"gml_Script_read_sv_st_value",svLee},{"gml_Script_set_sv_st_value",svPone}};
    for(auto& t:T) for(size_t i=0;i<R.D.cod.size();i++) if(R.D.cod[i].n==t.n){ R.ataj[i]=t.f; h++; break; }
    plat::registro("[atajos] %d de %d\n",h,(int)(sizeof T/sizeof*T)); }

// RM_COMPARA=1: cada llamada se hace de las dos formas desde el mismo estado y se comparan el resultado y lo escrito.
static bool igual(const Val& a,const Val& b,int p=0){ if(und(a)&&und(b)) return true; if(a.esNum()&&b.esNum()) return a.num()==b.num()||(a.num()!=a.num()&&b.num()!=b.num()); if(a.t!=b.t) return false; if(a.t==T_STR) return a.s()==b.s(); if(a.arr()){ auto &x=a.arr()->v,&y=b.arr()->v; if(x.size()!=y.size()) return false; if(p<4) for(size_t i=0;i<x.size();i++) if(!igual(x[i],y[i],p+1)) return false; return true; } return a.i==b.i; }
static bool comparando=false; static int salta=-1; static std::map<int,int64_t> bienC,cedeC; static int64_t malC=0;
static bool compara(int cod,Atajo f,const Val& yo,Val* a,int n,int dir,Val& r){ if(comparando) return false; if(salta==cod){ salta=-1; return false; } std::vector<Obj*> os; if(yo.obj()) os.push_back(yo.obj());
    std::vector<Tabla> antes,luego; for(Obj* o:os) antes.push_back(o->v); std::vector<Val> ar; for(int i=0;i<n;i++) ar.push_back(a[i*dir]); Val rn; bool hecho; { struct Q{ Q(){ comparando=true; } ~Q(){ comparando=false; } } q; hecho=f(yo,ar.data(),n,1,rn); } for(Obj* o:os) luego.push_back(o->v); for(size_t i=0;i<os.size();i++) os[i]->v=antes[i];
    salta=cod; r=R.corre(cod,yo,Val(),ar.data(),n,1); if(!hecho){ cedeC[cod]++; return true; } std::string e; if(!igual(rn,r)) e="resultado "+rn.str()+" / "+r.str(); for(size_t i=0;i<os.size();i++){ auto &x=luego[i],&y=os[i]->v; if(x.size()!=y.size()) e+=" tamano"; for(auto& z:y.e){ auto w=x.find(z.first); if(w==x.end()||!igual(w->second,z.second)) e+=" "+R.nombre[z.first]+"="+(w==x.end()?"falta":w->second.str().substr(0,40))+"/"+z.second.str().substr(0,40); } }
    if(e.empty()) bienC[cod]++; else if(malC++<20) plat::registro("[compara] DISTINTO %s:%s\n",R.D.cod[cod].n.substr(0,90).c_str(),e.c_str()); return true; }
void finCompara(){ if(!getenv("RM_COMPARA")) return; for(size_t i=0;i<R.ataj.size();i++) if(R.ataj[i]) plat::registro("[compara] %-80.80s iguales %lld cede %lld\n",R.D.cod[i].n.c_str(),(long long)bienC[(int)i],(long long)cedeC[(int)i]); plat::registro("[compara] distintas %lld\n",(long long)malC); }
bool atajo(int cod,const Val& yo,Val* a,int n,int dir,Val& r){ static const bool cmp=getenv("RM_COMPARA"); return cmp?compara(cod,R.ataj[cod],yo,a,n,dir,r):R.ataj[cod](yo,a,n,dir,r); }
// Huella de todo el estado del juego, para comprobar que con atajos y sin ellos pasa exactamente lo mismo (RM_HUELLA=pasos)
#include <unordered_set>
static uint64_t rev(uint64_t h){ h^=h>>31; h*=0x9E3779B97F4A7C15ull; return h^h>>29; }
static std::unordered_set<const Base*> visto;
static uint64_t hv(const Val& v,int p);
static uint64_t ho(Obj* o,int p){ if(!visto.insert(o).second||p>60) return 7; uint64_t h=0; for(auto& e:o->v.e) h+=rev(R.nombre[e.first].size()*31+e.first+hv(e.second,p+1)*3); return h; }
static uint64_t hv(const Val& v,int p){ if(v.t==T_IND||v.t==T_NDEF) return 1; if(v.t<=T_BOOL){ double d=v.num(); if(d==0) d=0; uint64_t u; memcpy(&u,&d,8); return rev(u+5); } if(v.t==T_STR) return rev(std::hash<std::string>()(v.s())); if(v.arr()){ if(!visto.insert(v.b).second) return 9; uint64_t h=11; for(auto& e:v.arr()->v) h=rev(h*3+hv(e,p+1)); return h; } if(v.obj()&&!v.obj()->esInst) return ho(v.obj(),p); return 13; }
void huella(){ static const int cada=getenv("RM_HUELLA")?atoi(getenv("RM_HUELLA")):0; static const int desde=getenv("RM_HUELLA_DESDE")?atoi(getenv("RM_HUELLA_DESDE")):0; if(!cada||R.pasos%cada||R.pasos<desde) return; visto.clear(); uint64_t g=ho(R.global.obj(),0),i=0; int n=0; std::map<int,uint64_t> po;
    for(auto& v:R.insts) if(Inst* q=aInst(v.obj())){ if(!q->viva) continue; n++; double z[]={(double)q->id,q->x,q->y,q->hs,q->vs,q->img,q->ang,q->ex,q->ey,q->alfa,(double)q->spr}; uint64_t h=17; for(double d:z) h=rev(h*3+hv(Val(d),0)); h+=ho(q,0); i+=h; po[q->o]+=h; }
    std::string s; if(getenv("RM_HUELLA_OBJ")) for(auto& k:po){ char b[96]; snprintf(b,96," %s:%x",R.D.obj[k.first].n.c_str(),(unsigned)k.second); s+=b; }

    fprintf(stderr,"[huella] %d sala %d n %d global %llx objetos %llx%s\n",(int)R.pasos,R.sala,n,(unsigned long long)g,(unsigned long long)i,s.c_str()); }
