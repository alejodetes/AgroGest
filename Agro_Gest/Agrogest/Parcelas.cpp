#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <cctype>
#include <iomanip>
#include <algorithm>
using namespace std;

/* ====== Modelo ====== */
struct Parcela {
    int id;
    string nombre;
    string semilla;
    string fecha; // AAAA-MM-DD
};

/* ====== Util: cadenas ====== */
static inline string trim(const string &s){
    size_t a=0,b=s.size();
    while(a<b && isspace((unsigned char)s[a])) ++a;
    while(b>a && isspace((unsigned char)s[b-1])) --b;
    return s.substr(a,b-a);
}
static inline string toLower(string s){
    for(char &c:s) c=(char)tolower((unsigned char)c);
    return s;
}
static inline string toTitleCase(const string &s){
    string out; out.reserve(s.size());
    bool nw=true;
    for(char ch: s){
        if(isspace((unsigned char)ch)){ nw=true; out.push_back(ch); }
        else { out.push_back(nw?(char)toupper((unsigned char)ch):(char)tolower((unsigned char)ch)); nw=false; }
    }
    return trim(out);
}
bool esNumero(const string& s){
    if(s.empty()) return false;
    for(char c:s) if(!isdigit((unsigned char)c)) return false;
    return true;
}

/* ====== Util: fechas ====== */
bool esBisiesto(int y){ return (y%4==0) && ((y%100!=0) || (y%400==0)); }
int diasEnMes(int m,int y){
    switch(m){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12: return 31;
        case 4: case 6: case 9: case 11: return 30;
        case 2: return esBisiesto(y)?29:28;
        default: return 0;
    }
}
int leerEnteroEnRango(const string& prompt,int minv,int maxv){
    int x;
    while(true){
        cout<<prompt;
        if(!(cin>>x)){ cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); cout<<"Valor inválido.\n"; continue; }
        if(x<minv||x>maxv){ cout<<"Debe estar entre "<<minv<<" y "<<maxv<<".\n"; continue; }
        return x;
    }
}
string leerFechaDMY(){
    int d=leerEnteroEnRango("Día (1-31): ",1,31);
    int m=leerEnteroEnRango("Mes (1-12): ",1,12);
    int a=leerEnteroEnRango("Año (1900-2100): ",1900,2100);
    int maxd=diasEnMes(m,a);
    while(d>maxd){
        cout<<"Ese mes del año "<<a<<" tiene "<<maxd<<" días.\n";
        d=leerEnteroEnRango("Día (1-31): ",1,31);
        maxd=diasEnMes(m,a);
    }
    ostringstream os;
    os<<setw(4)<<setfill('0')<<a<<"-"<<setw(2)<<setfill('0')<<m<<"-"<<setw(2)<<setfill('0')<<d;
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    return os.str();
}

/* ====== Persistencia ====== */
const string RUTA="parcelas.csv";
bool cargarCSV(vector<Parcela>& v,int& nextId){
    v.clear();
    ifstream fin(RUTA);
    if(!fin.is_open()){ nextId=1; return true; }
    string ln; int maxId=0;
    while(getline(fin,ln)){
        if(ln.empty()) continue;
        stringstream ss(ln);
        string sid,n,s,f;
        if(!getline(ss,sid,',')) continue;
        getline(ss,n,','); getline(ss,s,','); getline(ss,f,',');
        if(!esNumero(trim(sid))) continue;
        int id=stoi(sid);
        v.push_back({id,toTitleCase(trim(n)),toTitleCase(trim(s)),trim(f)});
        maxId=max(maxId,id);
    }
    nextId=maxId+1;
    return true;
}
bool guardarCSVCompleto(const vector<Parcela>& v){
    ofstream fout(RUTA,ios::out);
    if(!fout.is_open()) return false;
    for(const auto& p:v) fout<<p.id<<","<<p.nombre<<","<<p.semilla<<","<<p.fecha<<"\n";
    return true;
}

/* ====== Operaciones ====== */
void listar(const vector<Parcela>& v){
    if(v.empty()){ cout<<"No hay parcelas registradas.\n"; return; }
    cout<<"ID | NOMBRE | SEMILLA | FECHA\n";
    for(const auto& p:v) cout<<p.id<<" | "<<p.nombre<<" | "<<p.semilla<<" | "<<p.fecha<<"\n";
}
int buscarIndicePorId(const vector<Parcela>& v,int id){
    for(size_t i=0;i<v.size();++i) if(v[i].id==id) return (int)i;
    return -1;
}
void contarParcelas(const vector<Parcela>& v){ cout<<"Total: "<<v.size()<<"\n"; }
void crear(vector<Parcela>& v,int& nextId){
    Parcela p; p.id=nextId++;
    cout<<"Nombre: "; cin.ignore(numeric_limits<streamsize>::max(),'\n'); getline(cin,p.nombre);
    cout<<"Semilla: "; getline(cin,p.semilla);
    p.nombre=toTitleCase(trim(p.nombre));
    p.semilla=toTitleCase(trim(p.semilla));
    cout<<"Fecha (D-M-A):\n"; p.fecha=leerFechaDMY();
    v.push_back(p);
    if(guardarCSVCompleto(v)) cout<<"Creada ID "<<p.id<<".\n"; else cout<<"Error al guardar.\n";
}
void editar(vector<Parcela>& v){
    if(v.empty()){ cout<<"No hay parcelas.\n"; return; }
    int id; cout<<"ID a editar: "; cin>>id;
    int i=buscarIndicePorId(v,id);
    if(i==-1){ cout<<"No existe.\n"; return; }
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    string s;
    cout<<"Nuevo nombre (ENTER mantiene): "; getline(cin,s); if(!s.empty()) v[i].nombre=toTitleCase(trim(s));
    cout<<"Nueva semilla (ENTER mantiene): "; getline(cin,s); if(!s.empty()) v[i].semilla=toTitleCase(trim(s));
    cout<<"¿Cambiar fecha? (s/n): "; char c; cin>>c;
    if(c=='s'||c=='S'){ v[i].fecha=leerFechaDMY(); } else { cin.ignore(numeric_limits<streamsize>::max(),'\n'); }
    if(guardarCSVCompleto(v)) cout<<"Guardado.\n"; else cout<<"Error al guardar.\n";
}
void eliminarParcela(vector<Parcela>& v){
    if(v.empty()){ cout<<"No hay parcelas.\n"; return; }
    int id; cout<<"ID a eliminar: "; cin>>id;
    int i=buscarIndicePorId(v,id);
    if(i==-1){ cout<<"No existe.\n"; return; }
    v.erase(v.begin()+i);
    if(guardarCSVCompleto(v)) cout<<"Eliminada.\n"; else cout<<"Error al guardar.\n";
}

/* ====== Búsqueda ====== */
void buscarPorTiempo(const vector<Parcela>& v){
    if(v.empty()){ cout<<"No hay registros.\n"; return; }
    cout<<"\n-- Buscar por TIEMPO --\n1) Fecha exacta (AAAA-MM-DD)\n2) Rango (AAAA-MM-DD a AAAA-MM-DD)\n3) Año (AAAA)\nOpción: ";
    int op; cin>>op; cin.ignore(numeric_limits<streamsize>::max(),'\n');
    if(op==1){
        string f; cout<<"Fecha exacta: "; getline(cin,f); f=trim(f);
        bool ok=false; for(const auto& p:v) if(p.fecha==f){ cout<<p.id<<" | "<<p.nombre<<" | "<<p.semilla<<" | "<<p.fecha<<"\n"; ok=true; }
        if(!ok) cout<<"Sin resultados.\n";
    } else if(op==2){
        string a,b; cout<<"Desde: "; getline(cin,a); cout<<"Hasta: "; getline(cin,b); a=trim(a); b=trim(b);
        bool ok=false; for(const auto& p:v) if(p.fecha>=a && p.fecha<=b){ cout<<p.id<<" | "<<p.nombre<<" | "<<p.semilla<<" | "<<p.fecha<<"\n"; ok=true; }
        if(!ok) cout<<"Sin resultados.\n";
    } else if(op==3){
        string an; cout<<"Año: "; getline(cin,an); an=trim(an);
        bool ok=false; for(const auto& p:v) if(p.fecha.size()>=4 && p.fecha.substr(0,4)==an){ cout<<p.id<<" | "<<p.nombre<<" | "<<p.semilla<<" | "<<p.fecha<<"\n"; ok=true; }
        if(!ok) cout<<"Sin resultados.\n";
    } else { cout<<"Opción inválida.\n"; }
}
void buscarUnificado(const vector<Parcela>& v){
    if(v.empty()){ cout<<"No hay registros.\n"; return; }
    cout<<"\n-- Buscar --\n1) Por ID\n2) Por nombre (contiene)\n3) Por semilla (exacta)\n4) Por TIEMPO\nOpción: ";
    int op; cin>>op;
    if(op==1){
        int id; cout<<"ID: "; cin>>id;
        int i=buscarIndicePorId(v,id);
        if(i==-1) cout<<"No encontrada.\n"; else { const auto&p=v[i]; cout<<p.id<<" | "<<p.nombre<<" | "<<p.semilla<<" | "<<p.fecha<<"\n"; }
    } else if(op==2){
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        string t; cout<<"Texto en nombre: "; getline(cin,t); t=toLower(trim(t));
        bool ok=false; for(const auto& p:v){ string n=toLower(p.nombre); if(n.find(t)!=string::npos){ cout<<p.id<<" | "<<p.nombre<<" | "<<p.semilla<<" | "<<p.fecha<<"\n"; ok=true; } }
        if(!ok) cout<<"Sin coincidencias.\n";
    } else if(op==3){
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        string s; cout<<"Semilla: "; getline(cin,s); s=toLower(toTitleCase(trim(s)));
        bool ok=false; for(const auto& p:v){ if(toLower(p.semilla)==s){ cout<<p.id<<" | "<<p.nombre<<" | "<<p.fecha<<"\n"; ok=true; } }
        if(!ok) cout<<"No hay con esa semilla.\n";
    } else if(op==4){
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        buscarPorTiempo(v);
    } else { cout<<"Opción inválida.\n"; }
}

/* ====== Menú ====== */
void imprimirMenu(){
    cout<<"\n=== AGROGEST ===\n"
        <<"1. Crear parcela\n2. Listar parcelas\n3. Buscar\n4. Editar\n5. Eliminar\n6. Contar\n0. Salir\nOpcion: ";
}
int main(){
    vector<Parcela> parcelas; int nextId=1; cargarCSV(parcelas,nextId);
    int op;
    do{
        imprimirMenu();
        if(!(cin>>op)){ cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); cout<<"Opción inválida.\n"; continue; }
        switch(op){
            case 1: crear(parcelas,nextId); break;
            case 2: listar(parcelas); break;
            case 3: buscarUnificado(parcelas); break;
            case 4: editar(parcelas); break;
            case 5: eliminarParcela(parcelas); break;
            case 6: contarParcelas(parcelas); break;
            case 0: cout<<"Hasta luego.\n"; break;
            default: cout<<"Opción inválida.\n";
        }
    }while(op!=0);
    return 0;
}
