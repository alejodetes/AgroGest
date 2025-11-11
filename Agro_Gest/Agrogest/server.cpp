#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
#include "external/httplib.h"

using namespace std;
using namespace httplib;    


struct Parcela { int id; string nombre, semilla, fecha; };


static inline string trim(const string &s){ size_t a=0,b=s.size(); while(a<b&&isspace((unsigned char)s[a]))++a; while(b>a&&isspace((unsigned char)s[b-1]))--b; return s.substr(a,b-a);}
static inline string toLower(string s){ for(char &c:s) c=(char)tolower((unsigned char)c); return s; }
static inline string toTitleCase(const string &s){ string out; out.reserve(s.size()); bool nw=true; for(char ch:s){ if(isspace((unsigned char)ch)){ nw=true; out.push_back(ch);} else { out.push_back(nw?(char)toupper((unsigned char)ch):(char)tolower((unsigned char)ch)); nw=false; } } return trim(out);}


const string RUTA = "parcelas.csv";


bool cargar(vector<Parcela>& v, int &nextId){ v.clear(); ifstream f(RUTA); int maxId=0; if(!f.is_open()){ nextId=1; return true; } string ln; while(getline(f,ln)){ if(ln.empty()) continue; stringstream ss(ln); string sid, n, s, fe; getline(ss,sid,','); getline(ss,n,','); getline(ss,s,','); getline(ss,fe,','); if(sid.empty()) continue; int id=stoi(sid); v.push_back({id,toTitleCase(trim(n)),toTitleCase(trim(s)),trim(fe)}); maxId=max(maxId,id);} nextId=maxId+1; return true; }


bool guardar(const vector<Parcela>& v){ ofstream o(RUTA, ios::out); if(!o.is_open()) return false; for(const auto &p:v) o<<p.id<<","<<p.nombre<<","<<p.semilla<<","<<p.fecha<<"\n"; return true; }


string jsonAll(const vector<Parcela>& v){
ostringstream os; os << "["; bool first=true; for(const auto&p:v){ if(!first) os << ","; first=false; os << "{\"id\":"<<p.id<<",\"nombre\":\""<<p.nombre<<"\",\"semilla\":\""<<p.semilla<<"\",\"fecha\":\""<<p.fecha<<"\"}"; } os << "]"; return os.str();
}


int main(){
Server svr;

// CORS global: permitir llamadas desde el frontend local
svr.set_default_headers({
    {"Access-Control-Allow-Origin", "*"},
    {"Access-Control-Allow-Headers", "Content-Type"},
    {"Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS"}
});

// Preflight CORS
svr.Options(R"(/.*)", [](const Request&, Response& res){
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Headers", "Content-Type");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    res.status = 200;
});


svr.Get("/parcelas", [](const Request&, Response& res){ vector<Parcela> v; int n; cargar(v,n); res.set_content(jsonAll(v), "application/json"); });


svr.Post("/parcelas", [](const Request& req, Response& res){ vector<Parcela> v; int next; cargar(v,next);
// "{"nombre":"X","semilla":"Y","fecha":"AAAA-MM-DD"}"
string body = req.body; auto get=[&](const string& key){ auto pos=body.find("\""+key+"\""); if(pos==string::npos) return string(""); pos=body.find(":",pos); if(pos==string::npos) return string(""); pos=body.find('"',pos); auto end=body.find('"',pos+1); return body.substr(pos+1,end-pos-1); };
string nombre=toTitleCase(trim(get("nombre")));
string semilla=toTitleCase(trim(get("semilla")));
string fecha=trim(get("fecha"));
v.push_back({next,nombre,semilla,fecha});
guardar(v);
res.set_content("{\"ok\":true,\"id\":"+to_string(next)+"}","application/json");
});


svr.Put(R"(/parcelas/(\d+))", [](const Request& req, Response& res){ int id=stoi(req.matches[1]); vector<Parcela> v; int n; cargar(v,n); auto it=find_if(begin(v),end(v),[&](auto& p){return p.id==id;}); if(it==end(v)){ res.status=404; res.set_content("{\"error\":\"no encontrado\"}","application/json"); return; }
string body = req.body; auto get=[&](const string& key){ auto pos=body.find("\""+key+"\""); if(pos==string::npos) return string(""); pos=body.find(":",pos); if(pos==string::npos) return string(""); pos=body.find('"',pos); auto end=body.find('"',pos+1); return body.substr(pos+1,end-pos-1); };
string nombre=trim(get("nombre")); if(!nombre.empty()) it->nombre=toTitleCase(nombre);
string semilla=trim(get("semilla")); if(!semilla.empty()) it->semilla=toTitleCase(semilla);
string fecha=trim(get("fecha")); if(!fecha.empty()) it->fecha=fecha;
guardar(v); res.set_content("{\"ok\":true}","application/json");
});


svr.Delete(R"(/parcelas/(\d+))", [](const Request& req, Response& res){ int id=stoi(req.matches[1]); vector<Parcela> v; int n; cargar(v,n); auto it=remove_if(begin(v),end(v),[&](auto& p){return p.id==id;}); if(it==end(v)){ res.status=404; res.set_content("{\"error\":\"no encontrado\"}","application/json"); return; } v.erase(it,end(v)); guardar(v); res.set_content("{\"ok\":true}","application/json"); });


cout << "Servidor en http://127.0.0.1:8080\n";
svr.listen("127.0.0.1", 8080);
}
