#define ZONA int x0=std::max(0,(int)a[1].num()),y0=std::max(0,(int)a[2].num()),x1=std::min(g.w-1,(int)a[3].num()),y1=std::min(g.h-1,(int)a[4].num());
// Cuarta tanda (incluida en fn.cpp): lo que pide The friends of Ringo Ishikawa y el motor de partida no tenia.
// Solo funciones del motor de GameMaker; nada del juego.
// Choques con zona, punto y linea. Los pixeles se miran por su centro.
static Inst* enZona(Ctx& c,double x1,double y1,double x2,double y2,const Val& o,bool prec,bool sinYo){
    if(x1>x2) std::swap(x1,x2); if(y1>y2) std::swap(y1,y2);
    Inst* r=nullptr,*mi=yo(c);
    cada(o,c,[&](Inst* q){
        Forma f; if((sinYo&&q==mi)||!forma(q,q->x,q->y,f)) return true;
        if(x2<f.b[0]||x1>=f.b[2]||y2<f.b[1]||y1>=f.b[3]) return true;
        if(prec&&f.tipo){
            bool toca=false; double l=floor(std::max(x1,f.b[0])),t=floor(std::max(y1,f.b[1])),d=std::min(x2,f.b[2]),b=std::min(y2,f.b[3]);
            for(double y=t;y<=b&&!toca;y++) for(double x=l;x<=d;x++) if(dentro(f,q->x,q->y,x+.5,y+.5)){ toca=true; break; }
            if(!toca) return true;
        }
        r=q; return false; });
    return r; }
static bool recorta(const double* b,double& x1,double& y1,double& x2,double& y2){ // Liang-Barsky contra la caja
    double t0=0,t1=1,dx=x2-x1,dy=y2-y1,p[4]={-dx,dx,-dy,dy},q[4]={x1-b[0],b[2]-x1,y1-b[1],b[3]-y1};
    for(int i=0;i<4;i++){ if(p[i]==0){ if(q[i]<0) return false; continue; } double t=q[i]/p[i]; if(p[i]<0) t0=std::max(t0,t); else t1=std::min(t1,t); if(t0>t1) return false; }
    double X=x1,Y=y1; x1=X+dx*t0; y1=Y+dy*t0; x2=X+dx*t1; y2=Y+dy*t1; return true; }
static Inst* enLinea(Ctx& c,double x1,double y1,double x2,double y2,const Val& o,bool prec,bool sinYo){
    Inst* r=nullptr,*mi=yo(c);
    cada(o,c,[&](Inst* q){
        Forma f; if((sinYo&&q==mi)||!forma(q,q->x,q->y,f)) return true;
        double a=x1,b=y1,d=x2,e=y2; if(!recorta(f.b,a,b,d,e)) return true;
        if(prec&&f.tipo){ int n=(int)ceil(std::max(fabs(d-a),fabs(e-b))); bool toca=false;
            for(int i=0;i<=n&&!toca;i++){ double k=n?(double)i/n:0; toca=dentro(f,q->x,q->y,floor(a+(d-a)*k)+.5,floor(b+(e-b)*k)+.5); }
            if(!toca) return true; }
        r=q; return false; });
    return r; }
static Val oNadie(Inst* i){ return i?Val(T_OBJ,i):Val(-4); }
bool leeArchivo(const std::string& n,std::string& t){ bool ok; t=lee(n,ok); return ok; }
bool escribeArchivo(const std::string& n,std::string t){ return escribe(n,std::move(t)); }
static void registrar4(){
    F("collision_rectangle"){ NU return oNadie(enZona(c,a[0].num(),a[1].num(),a[2].num(),a[3].num(),a[4],k>5&&a[5].si(),k>6&&a[6].si())); };
    F("collision_point"){ NU return oNadie(enZona(c,a[0].num(),a[1].num(),a[0].num(),a[1].num(),a[2],k>3&&a[3].si(),k>4&&a[4].si())); };
    F("collision_line"){ NU return oNadie(enLinea(c,a[0].num(),a[1].num(),a[2].num(),a[3].num(),a[4],k>5&&a[5].si(),k>6&&a[6].si())); };
    // rejillas
    F("ds_grid_add"){ NU RJ int x=(int)a[1].num(),y=(int)a[2].num(); if(x>=0&&y>=0&&x<g.w&&y<g.h){ Val& z=g.en(x,y); if(z.t==T_STR&&a[3].t==T_STR) z=z.s()+a[3].s(); else z=z.num()+a[3].num(); } return {}; };
    F("ds_grid_value_y"){ NU RJ ZONA for(int x=x0;x<=x1;x++) for(int y=y0;y<=y1;y++){ Val& z=g.en(x,y); if((z.t==T_STR)==(a[5].t==T_STR)&&(z.t==T_STR?z.s()==a[5].s():z.num()==a[5].num())) return y; } return -1; };
    F("ds_grid_sort"){ NU RJ int q=(int)a[1].num(); bool sube=a[2].si(); if(q<0||q>=g.w) return {}; std::vector<int> o(g.h); for(int i=0;i<g.h;i++) o[i]=i;
        auto menor=[&](int i,int j){ Val&x=g.en(q,i),&y=g.en(q,j); if(x.t==T_STR&&y.t==T_STR) return x.s()<y.s(); if((x.t==T_STR)!=(y.t==T_STR)) return x.t!=T_STR; return x.num()<y.num(); };
        std::stable_sort(o.begin(),o.end(),[&](int i,int j){ return sube?menor(i,j):menor(j,i); });
        std::vector<Val> v((size_t)g.w*g.h); for(int x=0;x<g.w;x++) for(int y=0;y<g.h;y++) v[(size_t)x*g.h+y]=g.en(x,o[y]); g.v=std::move(v); return {}; };
    F("path_get_x"){ NU double x=0,y=0; puntoDe(ca.de(a[0],"el camino"),a[1].num(),x,y); return x; };
    F("path_get_y"){ NU double x=0,y=0; puntoDe(ca.de(a[0],"el camino"),a[1].num(),x,y); return y; };
    F("instance_deactivate_all"){ NU Inst* mi=yo(c); for(auto& z:R.insts){ auto* i=(Inst*)z.b; if(i->viva&&!(a[0].si()&&i==mi)) i->activa=false; } return {}; };
    F("instance_activate_all"){ NU for(auto& z:R.insts) ((Inst*)z.b)->activa=true; return {}; };
    // mascara de un sprite: modo 0 caja automatica, 1 entera, 2 a mano; clase 0 por pixel, el resto por caja
    F("sprite_collision_mask"){ NU int s=(int)a[0].num(); if(s<0||s>=(int)R.D.spr.size()) return {}; auto& S=R.D.spr[s]; int modo=(int)a[2].num(),clase=(int)a[7].num();
        if(modo==1){ S.ml=S.mt=0; S.mr=S.w-1; S.mb=S.h-1; } if(modo==2){ S.ml=(int)a[3].num(); S.mt=(int)a[4].num(); S.mr=(int)a[5].num(); S.mb=(int)a[6].num(); } S.sep=clase==0?1:0; return {}; };
    // salas y vistas cambiadas por el juego antes de entrar
    F("room_next"){ NU int n=(int)a[0].num()+1; return n<(int)R.D.salaPos.size()?n:-1; }; F("room_previous"){ NU return (int)a[0].num()-1; };
    F("room_set_background_color"){ NU auto& v=R.vistas[(int)a[0].num()]; v.fondo=(uint32_t)(int64_t)a[1].num()&0xffffff; v.hayFondo=true; return {}; };
    F("room_set_view_enabled"){ NU R.vistas[(int)a[0].num()].activa=a[1].si(); return {}; };
    F("room_get_camera"){ NU auto i=R.vistas.find((int)a[0].num()); return i!=R.vistas.end()&&a[1].num()==0?i->second.cam:-1; };
    F("room_set_camera"){ NU if(a[1].num()==0) R.vistas[(int)a[0].num()].cam=(int)a[2].num(); return {}; };
    F("room_set_viewport"){ NU if(a[1].num()==0){ auto& v=R.vistas[(int)a[0].num()]; v.vis=a[2].si(); v.w=a[5].num(); v.h=a[6].num(); } return {}; };
    F("string_hash_to_newline"){ NU std::string s=a[0].str(),r; if(s.find('#')==std::string::npos) return a[0].t==T_STR?a[0]:Val(s); for(size_t i=0;i<s.size();i++){ if(s[i]=='\\'&&i+1<s.size()&&s[i+1]=='#'){ r+='#'; i++; } else if(s[i]=='#') r+='\n'; else r+=s[i]; } return r; };
    F("get_integer"){ NU return a[1].num(); };
    F("buffer_save_async"){ NU auto& b=bu.de(a[0],"el buffer"); size_t o=(size_t)std::max(0.,a[2].num()),n=(size_t)std::max(0.,a[3].num()); o=std::min(o,b.d.size()); n=std::min(n,b.d.size()-o); escribe(a[1].str(),std::string(b.d.begin()+o,b.d.begin()+o+n)); return 0; };
    // sin equivalente en la Vita o sin efecto en este motor
    for(auto n:{"layer_force_draw_depth","font_add_enable_aa","gml_release_mode","xboxlive_get_user","xboxlive_set_savedata_user","xboxlive_achievements_set_progress","external_define","external_call","steam_stats_ready","steam_initialised"}) F(n){ NU return 0; };
    for(auto n:{"steam_get_persona_name","steam_lobby_list_get_data"}) F(n){ NU return ""; };
}
