// Paginas de texturas en 8 bits: un indice por punto y una paleta de 256 colores por cada celda de 64x64.
// 4 veces menos memoria que RGBA y sin perdida mientras la celda no pase de 256 colores; si pasa, se agrupan los mas parecidos.
#pragma once
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <vector>
namespace paleta {
static const int L=64;
inline bool vale(int w,int h){ return !(w%256)&&!(h%L)&&w<=4096&&(size_t)w*h>262144; }
// textura de paletas: 1024 de ancho (4 celdas por fila)
inline int altoPal(int w,int h){ return w/L/4*(h/L); }
struct Col{ uint8_t c[4]; int n,caja; };
// Una celda (p = primer punto, paso en puntos). Escribe indices y paleta; devuelve cuantos puntos se alejan mas de 8 en algun canal.
inline int celda(const uint8_t* p,int paso,uint8_t* ix,int pasoIx,uint8_t* pal){
    static uint32_t clave[8192]; static int16_t donde[8192]; static uint16_t num[L*L]; static std::vector<Col> v; v.clear(); memset(donde,255,sizeof donde); memset(pal,0,1024);
    for(int y=0;y<L;y++) for(int x=0;x<L;x++){ uint32_t k; memcpy(&k,p+((size_t)y*paso+x)*4,4); if(!(k>>24)) k=0; uint32_t h=(k*2654435761u)>>19; while(donde[h]>=0&&clave[h]!=k) h=(h+1)&8191; if(donde[h]<0){ clave[h]=k; donde[h]=(int16_t)v.size(); Col c; memcpy(c.c,&k,4); c.n=0; c.caja=(int)v.size(); v.push_back(c); } v[donde[h]].n++; num[y*L+x]=(uint16_t)donde[h]; }
    int mal=0;
    if(v.size()<=256){ for(size_t i=0;i<v.size();i++) memcpy(pal+i*4,v[i].c,4); }
    else { // el transparente se queda aparte (entrada 0); el resto por cortes en la mediana
        std::vector<int> o; for(size_t i=0;i<v.size();i++) if(v[i].c[3]) o.push_back((int)i); else v[i].caja=0;
        struct Caja{ int a,b,eje; int64_t peso; }; auto mide=[&](int a,int b){ Caja q{a,b,0,0}; int mn[4]={255,255,255,255},mx[4]={}; int64_t n=0; for(int i=a;i<b;i++){ n+=v[o[i]].n; for(int j=0;j<4;j++){ mn[j]=std::min(mn[j],(int)v[o[i]].c[j]); mx[j]=std::max(mx[j],(int)v[o[i]].c[j]); } } int r=0; for(int j=0;j<4;j++) if(mx[j]-mn[j]>r){ r=mx[j]-mn[j]; q.eje=j; } q.peso=b-a>1?(int64_t)r*r*(8+std::min<int64_t>(n,64)):0; return q; };
        std::vector<Caja> cj{mide(0,(int)o.size())};
        while(cj.size()<255){ auto m=std::max_element(cj.begin(),cj.end(),[](const Caja& a,const Caja& b){ return a.peso<b.peso; }); if(!m->peso) break; Caja q=*m; std::sort(o.begin()+q.a,o.begin()+q.b,[&](int a,int b){ return v[a].c[q.eje]<v[b].c[q.eje]; }); int lo=v[o[q.a]].c[q.eje],hi=v[o[q.b-1]].c[q.eje],c=q.a+1; while(c<q.b-1&&v[o[c]].c[q.eje]*2<=lo+hi) c++; *m=mide(q.a,c); cj.push_back(mide(c,q.b)); }
        for(size_t k=0;k<cj.size();k++){ int64_t s[4]={},n=0; for(int i=cj[k].a;i<cj[k].b;i++){ Col& c=v[o[i]]; c.caja=(int)k+1; n+=c.n; for(int j=0;j<4;j++) s[j]+=(int64_t)c.c[j]*c.n; } uint8_t* d=pal+(k+1)*4; for(int j=0;j<4;j++) d[j]=(uint8_t)((s[j]+n/2)/n); for(int i=cj[k].a;i<cj[k].b;i++) for(int j=0;j<4;j++) if(abs(v[o[i]].c[j]-d[j])>8){ mal+=v[o[i]].n; break; } } }
    for(int y=0;y<L;y++) for(int x=0;x<L;x++) ix[(size_t)y*pasoIx+x]=(uint8_t)v[num[y*L+x]].caja;
    return mal; }
}
