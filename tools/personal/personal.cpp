// VpkPersonal: hace el VPK personal de cada uno con su propia copia del juego. Para Windows, sin instalar nada.
//   Arrastrar la carpeta del juego (o su data.win) encima del programa, o: VpkPersonal.exe CARPETA [--motor f.vpk] [--imagenes DIR] [--salida DIR]
// Mete en el VPK del motor los originales TAL CUAL (no convierte nada: eso lo hace la Vita) y las imagenes propias para la LiveArea.
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <bcrypt.h>
#include <zlib.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <map>
#include <string>
#include <vector>
namespace fs=std::filesystem; using Bytes=std::vector<uint8_t>;
#ifndef SHA_JUEGO
#error "falta SHA_JUEGO"
#endif
static const char* SHA=SHA_JUEGO; static const char* MINIMA="00.14";   // desde la 0.1.4 el motor busca el juego dentro del VPK
struct Fallo{ std::string t; };
[[noreturn]] static void falla(const std::string& t){ throw Fallo{t}; }
static std::string u8(const fs::path& p){ auto s=p.u8string(); return std::string(s.begin(),s.end()); }
static Bytes lee(const fs::path& p){ FILE* f=_wfopen(p.c_str(),L"rb"); if(!f) falla("No puedo abrir "+u8(p)); std::error_code e; Bytes b((size_t)fs::file_size(p,e)); size_t n=fread(b.data(),1,b.size(),f); fclose(f); if(e||n!=b.size()) falla("No puedo leer entero "+u8(p)); return b; }
static std::string sha(const Bytes& b){ uint8_t h[32]; BCRYPT_ALG_HANDLE a; if(BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0)) falla("Windows no da SHA-256"); BCRYPT_HASH_HANDLE q; BCryptCreateHash(a,&q,nullptr,0,nullptr,0,0); BCryptHashData(q,(PUCHAR)b.data(),(ULONG)b.size(),0); NTSTATUS r=BCryptFinishHash(q,h,32,0); BCryptDestroyHash(q); BCryptCloseAlgorithmProvider(a,0); if(r) falla("Fallo al calcular el SHA-256"); std::string s; char z[3]; for(int x:h){ snprintf(z,3,"%02x",x); s+=z; } return s; }

// ---- ZIP
struct Ent{ std::string n; uint16_t met=0; uint32_t crc=0,tam=0; Bytes z; };
static uint32_t g4(const Bytes& b,size_t p){ if(p+4>b.size()) falla("VPK cortado"); return b[p]|b[p+1]<<8|b[p+2]<<16|(uint32_t)b[p+3]<<24; }
static uint16_t g2(const Bytes& b,size_t p){ if(p+2>b.size()) falla("VPK cortado"); return (uint16_t)(b[p]|b[p+1]<<8); }
static void p2(Bytes& b,unsigned v){ b.push_back((uint8_t)v); b.push_back((uint8_t)(v>>8)); } static void p4(Bytes& b,uint32_t v){ p2(b,v&0xffff); p2(b,v>>16); }
static std::vector<Ent> abreZip(const Bytes& b){ if(b.size()<22) falla("El VPK no es valido"); size_t e=b.size()-22; while(g4(b,e)!=0x06054b50){ if(!e--) falla("El VPK no es valido"); } std::vector<Ent> r; size_t p=g4(b,e+16); for(int i=0,n=g2(b,e+10);i<n;i++){ if(g4(b,p)!=0x02014b50) falla("El VPK no es valido"); Ent q; q.met=g2(b,p+10); q.crc=g4(b,p+16); size_t c=g4(b,p+20); q.tam=g4(b,p+24); unsigned a=g2(b,p+28),x=g2(b,p+30),m=g2(b,p+32); size_t l=g4(b,p+42); if(p+46+a>b.size()) falla("VPK cortado"); q.n.assign((const char*)&b[p+46],a); size_t d=l+30+g2(b,l+26)+g2(b,l+28); if(d+c>b.size()) falla("VPK cortado"); q.z.assign(b.begin()+d,b.begin()+d+c); if(!q.n.empty()&&q.n.back()!='/') r.push_back(std::move(q)); p+=46+a+x+m; } return r; }
static Bytes saca(const Ent& q){ Bytes o; if(q.met==0) o=q.z; else if(q.met==8){ o.resize(q.tam); z_stream s{}; inflateInit2(&s,-15); uint8_t cero=0; s.next_in=(Bytef*)q.z.data(); s.avail_in=(uInt)q.z.size(); s.next_out=o.empty()?&cero:o.data(); s.avail_out=(uInt)o.size(); int r=inflate(&s,Z_FINISH); inflateEnd(&s); if(r!=Z_STREAM_END) falla("Archivo danado dentro del VPK: "+q.n); } else falla("Compresion desconocida en el VPK"); if(crc32(0,o.data(),(uInt)o.size())!=q.crc) falla("Archivo danado dentro del VPK: "+q.n); return o; }
static Ent mete(const std::string& n,const Bytes& d){ Ent q; q.n=n; q.tam=(uint32_t)d.size(); q.crc=crc32(0,d.data(),(uInt)d.size()); z_stream s{}; deflateInit2(&s,6,Z_DEFLATED,-15,8,Z_DEFAULT_STRATEGY); q.z.resize(deflateBound(&s,(uLong)d.size())); s.next_in=(Bytef*)d.data(); s.avail_in=(uInt)d.size(); s.next_out=q.z.data(); s.avail_out=(uInt)q.z.size(); if(deflate(&s,Z_FINISH)!=Z_STREAM_END) falla("Fallo al comprimir"); q.z.resize(s.total_out); deflateEnd(&s); q.met=8; if(q.z.size()>=d.size()){ q.met=0; q.z=d; } return q; }
static Bytes haceZip(const std::vector<Ent>& v){ Bytes b,c; for(auto& q:v){ uint32_t l=(uint32_t)b.size(); auto cab=[&](Bytes& o){ p2(o,0); p2(o,q.met); p2(o,0); p2(o,0x21); p4(o,q.crc); p4(o,(uint32_t)q.z.size()); p4(o,q.tam); p2(o,(unsigned)q.n.size()); p2(o,0); }; p4(b,0x04034b50); p2(b,20); cab(b); b.insert(b.end(),q.n.begin(),q.n.end()); b.insert(b.end(),q.z.begin(),q.z.end()); p4(c,0x02014b50); p2(c,20); p2(c,20); cab(c); p2(c,0); p2(c,0); p2(c,0); p4(c,0); p4(c,l); c.insert(c.end(),q.n.begin(),q.n.end()); }
    uint32_t l=(uint32_t)b.size(); b.insert(b.end(),c.begin(),c.end()); p4(b,0x06054b50); p2(b,0); p2(b,0); p2(b,(unsigned)v.size()); p2(b,(unsigned)v.size()); p4(b,(uint32_t)c.size()); p4(b,l); p2(b,0); return b; }
static std::string sfo(const Bytes& b,const char* k){ uint32_t kt=g4(b,8),dt=g4(b,12),n=g4(b,16); for(uint32_t i=0;i<n;i++){ size_t e=20+i*16,a=kt+g2(b,e),d=dt+g4(b,e+12),l=g4(b,e+4); if(a>=b.size()||d+l>b.size()) break; if(!strncmp((const char*)&b[a],k,b.size()-a)) return std::string((const char*)&b[d],strnlen((const char*)&b[d],l)); } return ""; }

// ---- Imagen: recorta al centro, ajusta y guarda PNG de 8 bits con 256 colores (el unico que instala la Vita)
static void trozo(Bytes& o,const char* t,const Bytes& d){ auto be=[&](uint32_t v){ for(int i=24;i>=0;i-=8) o.push_back((uint8_t)(v>>i)); }; be((uint32_t)d.size()); size_t a=o.size(); o.insert(o.end(),t,t+4); o.insert(o.end(),d.begin(),d.end()); be(crc32(0,&o[a],(uInt)(o.size()-a))); }
static Bytes png(const fs::path& p,int w,int h){ using namespace Gdiplus; Bitmap in(p.c_str()); if(in.GetLastStatus()!=Ok||!in.GetWidth()||!in.GetHeight()) falla("No es una imagen valida: "+u8(p)); double iw=in.GetWidth(),ih=in.GetHeight(),e=std::max(w/iw,h/ih),cw=w/e,ch=h/e;
    Bitmap b(w,h,PixelFormat24bppRGB); { Graphics g(&b); g.Clear(Color(0,0,0)); g.SetInterpolationMode(InterpolationModeHighQualityBicubic); g.SetPixelOffsetMode(PixelOffsetModeHighQuality); ImageAttributes at; at.SetWrapMode(WrapModeTileFlipXY); if(g.DrawImage(&in,RectF(0,0,(REAL)w,(REAL)h),(REAL)((iw-cw)/2),(REAL)((ih-ch)/2),(REAL)cw,(REAL)ch,UnitPixel,&at)!=Ok) falla("No puedo ajustar "+u8(p)); }
    struct C{ uint8_t c[3]; }; std::vector<C> q; q.reserve((size_t)w*h); Rect re(0,0,w,h); BitmapData bd; if(b.LockBits(&re,ImageLockModeRead,PixelFormat24bppRGB,&bd)!=Ok) falla("No puedo leer "+u8(p)); for(int y=0;y<h;y++){ auto* f=(uint8_t*)bd.Scan0+y*bd.Stride; for(int x=0;x<w;x++) q.push_back({{f[x*3+2],f[x*3+1],f[x*3]}}); } b.UnlockBits(&bd);
    // paleta: se parte por la mitad el grupo de colores mas ancho hasta tener 256
    auto s=q; struct G{ size_t a,b; int eje,ancho; }; auto mide=[&](size_t a,size_t z){ int mi[3]={255,255,255},ma[3]={}; for(size_t i=a;i<z;i++) for(int k=0;k<3;k++){ mi[k]=std::min<int>(mi[k],s[i].c[k]); ma[k]=std::max<int>(ma[k],s[i].c[k]); } G g{a,z,0,-1}; for(int k=0;k<3;k++) if(ma[k]-mi[k]>g.ancho){ g.eje=k; g.ancho=ma[k]-mi[k]; } return g; }; std::vector<G> v{mide(0,s.size())};
    while(v.size()<256){ auto m=std::max_element(v.begin(),v.end(),[](auto& x,auto& y){ return x.ancho<y.ancho; }); if(m->ancho<=0) break; G g=*m; int k=g.eje; std::sort(s.begin()+g.a,s.begin()+g.b,[k](auto& x,auto& y){ return x.c[k]<y.c[k]; }); size_t c=(g.a+g.b)/2; uint8_t mc=s[c].c[k]; while(c>g.a&&s[c-1].c[k]==mc) c--; if(c==g.a) while(c<g.b&&s[c].c[k]==mc) c++; *m=mide(g.a,c); v.push_back(mide(c,g.b)); }
    Bytes pal(768); for(size_t i=0;i<v.size();i++) for(int k=0;k<3;k++){ uint64_t t=0; for(size_t j=v[i].a;j<v[i].b;j++) t+=s[j].c[k]; size_t n=v[i].b-v[i].a; pal[i*3+k]=(uint8_t)((t+n/2)/n); }
    Bytes cru; std::vector<float> er((size_t)(w+2)*3),sg((size_t)(w+2)*3); for(int y=0;y<h;y++){ cru.push_back(0); std::fill(sg.begin(),sg.end(),0.f); for(int x=0;x<w;x++){ float c[3]; for(int k=0;k<3;k++) c[k]=std::clamp(q[(size_t)y*w+x].c[k]+er[(x+1)*3+k],0.f,255.f); int me=0; float md=1e9f; for(size_t i=0;i<v.size();i++){ float d=0; for(int k=0;k<3;k++){ float z=c[k]-pal[i*3+k]; d+=z*z; } if(d<md){ md=d; me=(int)i; } } cru.push_back((uint8_t)me); for(int k=0;k<3;k++){ float z=c[k]-pal[me*3+k]; if(x+1<w) er[(x+2)*3+k]+=z*7/16; sg[x*3+k]+=z*3/16; sg[(x+1)*3+k]+=z*5/16; if(x+1<w) sg[(x+2)*3+k]+=z/16; } } er.swap(sg); }
    Bytes z(compressBound((uLong)cru.size())); uLongf zl=(uLongf)z.size(); compress2(z.data(),&zl,cru.data(),(uLong)cru.size(),9); z.resize(zl); Bytes o={0x89,'P','N','G',13,10,26,10},c; for(int t:{w,h}) for(int i=24;i>=0;i-=8) c.push_back((uint8_t)(t>>i)); for(int t:{8,3,0,0,0}) c.push_back((uint8_t)t); trozo(o,"IHDR",c); trozo(o,"PLTE",pal); trozo(o,"IDAT",z); trozo(o,"IEND",{}); return o; }

// ---- Juego: la carpeta que se pasa o la de Steam
static fs::path buscaSteam(){ wchar_t s[1024]; DWORD n=sizeof s; std::vector<fs::path> l; if(!RegGetValueW(HKEY_CURRENT_USER,L"Software\\Valve\\Steam",L"SteamPath",RRF_RT_REG_SZ,nullptr,s,&n)){ l.push_back(s); std::error_code e; fs::path v=fs::path(s)/"steamapps/libraryfolders.vdf"; if(fs::exists(v,e)){ Bytes b=lee(v); std::string t(b.begin(),b.end()); size_t p=0; while((p=t.find("\"path\"",p))!=std::string::npos){ size_t a=t.find('"',p+6),z=a==std::string::npos?a:t.find('"',a+1); if(z==std::string::npos) break; std::string r; for(size_t i=a+1;i<z;i++){ if(t[i]=='\\'&&i+1<z) i++; r+=t[i]; } l.push_back(fs::path(std::u8string(r.begin(),r.end()))); p=z; } } } for(auto& q:l){ std::error_code e; fs::path j=q/"steamapps/common/The friends of Ringo Ishikawa"; if(fs::exists(j/"data.win",e)) return j; } return {}; }

static int haz(int n,wchar_t** a){
    fs::path juego,mot,ima,sal; wchar_t yo[2048]; GetModuleFileNameW(nullptr,yo,2048); fs::path aqui=fs::path(yo).parent_path(); mot=aqui/"TFORIVita-motor.vpk"; ima=aqui/"imagenes"; sal=aqui/"personal"; std::error_code ec;
    for(int i=1;i<n;i++){ std::wstring o=a[i]; auto val=[&]{ if(++i>=n) falla("Falta el valor de una opcion"); return fs::path(a[i]); }; if(o==L"--motor") mot=val(); else if(o==L"--imagenes") ima=val(); else if(o==L"--salida") sal=val(); else juego=o; }
    if(juego.empty()){ juego=buscaSteam(); if(juego.empty()) falla("No encuentro el juego. Arrastra la carpeta del juego encima de este programa."); puts("Juego encontrado en Steam."); }
    if(!fs::is_directory(juego,ec)) juego=juego.parent_path();
    for(auto f:{"data.win","options.ini"}) if(!fs::exists(juego/f,ec)) falla(std::string("Falta ")+f+" en "+u8(juego));
    puts("1/4 Comprobando la version del juego..."); Bytes dw=lee(juego/"data.win"); std::string h=sha(dw); if(h!=SHA) falla("Esta version del juego no es la admitida (Steam, build 24302590).\n  SHA-256 de tu data.win: "+h+"\n  El admitido:            "+SHA);
    puts("2/4 Abriendo el motor..."); if(!fs::exists(mot,ec)) falla("Falta el VPK del motor: "+u8(mot)); auto v=abreZip(lee(mot)); std::map<std::string,size_t> d; for(size_t i=0;i<v.size();i++) d[v[i].n]=i;
    for(auto f:{"eboot.bin","sce_sys/param.sfo","sce_sys/livearea/contents/template.xml"}) if(!d.count(f)) falla(std::string("Al VPK del motor le falta ")+f); for(auto& q:v){ saca(q); if(q.n=="pruebas.txt"||q.n.rfind("juego/",0)==0) falla("Ese VPK no es el del motor publico"); }
    Bytes pf=saca(v[d["sce_sys/param.sfo"]]); std::string ver=sfo(pf,"APP_VER"),id=sfo(pf,"TITLE_ID"); if(id!="TFRI00001") falla("Ese VPK no es de este port"); if(ver<MINIMA) falla("El motor es la version "+ver+" y hace falta la "+MINIMA+" o posterior");
    puts("3/4 Imagenes propias..."); static const struct{ const char *n,*r; int w,h; } I[]={{"icono","sce_sys/icon0.png",128,128},{"carga","sce_sys/pic0.png",960,544},{"boton","sce_sys/livearea/contents/startup.png",280,158},{"fondo","sce_sys/livearea/contents/bg.png",840,500}}; std::string si,no;
    auto pon=[&](const std::string& k,const Bytes& b){ Ent e=mete(k,b); if(d.count(k)) v[d[k]]=std::move(e); else { d[k]=v.size(); v.push_back(std::move(e)); } };
    for(auto& q:I){ fs::path f; for(auto x:{".png",".jpg",".jpeg",".bmp"}) if(fs::exists(ima/(std::string(q.n)+x),ec)){ f=ima/(std::string(q.n)+x); break; } if(f.empty()){ no+=std::string(no.empty()?"":", ")+q.n; continue; } pon(q.r,png(f,q.w,q.h)); si+=std::string(si.empty()?"":", ")+q.n; }
    if(!si.empty()){ const char* k="sce_sys/livearea/contents/template.xml"; Bytes b=saca(v[d[k]]); std::string t(b.begin(),b.end()); size_t p=t.find("content-rev=\""); if(p!=std::string::npos){ p+=13; size_t z=t.find('"',p); int r=atoi(t.c_str()+p); t.replace(p,z-p,std::to_string(r+1)); } pon(k,Bytes(t.begin(),t.end())); } // para que la Vita refresque la LiveArea
    puts("4/4 Metiendo el juego (tarda unos segundos)..."); pon("juego/data.win",dw); pon("juego/options.ini",lee(juego/"options.ini")); Bytes z=haceZip(v);
    fs::create_directories(sal,ec); fs::path f=sal/"ThefriendsofRingoIshikawaVita-personal.vpk",t=f; t+=".tmp"; FILE* o=_wfopen(t.c_str(),L"wb"); if(!o) falla("No puedo escribir en "+u8(sal)); bool ok=fwrite(z.data(),1,z.size(),o)==z.size(); ok=fclose(o)==0&&ok; if(!ok){ fs::remove(t,ec); falla("No cabe o no puedo escribir "+u8(t)); }
    { auto w=abreZip(lee(t)); bool bien=w.size()==v.size(); for(auto& q:w){ Bytes b=saca(q); if(q.n=="juego/data.win") bien=bien&&b==dw; } if(!bien){ fs::remove(t,ec); falla("El VPK no ha salido bien. Vuelve a intentarlo."); } } if(!MoveFileExW(t.c_str(),f.c_str(),MOVEFILE_REPLACE_EXISTING)) falla("No puedo sustituir "+u8(f));
    printf("\nHECHO: %s (%u MB)\n\nQue lleva este VPK:\n  - El motor %s, con sus 3 atajos nativos (los mismos que el VPK publico).\n  - Tu juego original: data.win y options.ini, sin convertir. No hay que copiar nada mas a la consola.\n  - Imagenes tuyas: %s.\n",u8(f).c_str(),(unsigned)(z.size()>>20),ver.c_str(),si.empty()?"ninguna":si.c_str()); if(!no.empty()) printf("  - Imagenes del port: %s.\n",no.c_str());
    puts("\nEs SOLO para ti: lleva el juego. No lo subas ni lo compartas.\nSustituye al VPK publico (misma aplicacion) y conserva tus partidas."); return 0; }

int wmain(int n,wchar_t** a){ SetConsoleOutputCP(CP_UTF8); DWORD ps[2]; bool sola=GetConsoleProcessList(ps,2)==1; Gdiplus::GdiplusStartupInput gi; ULONG_PTR tk; Gdiplus::GdiplusStartup(&tk,&gi,nullptr); int r=1; try{ r=haz(n,a); }catch(const Fallo& f){ printf("\nERROR: %s\n",f.t.c_str()); }catch(const std::exception& e){ printf("\nERROR: %s\n",e.what()); } if(sola){ puts("\nPulsa Intro para cerrar."); getchar(); } fflush(stdout); return r; }
