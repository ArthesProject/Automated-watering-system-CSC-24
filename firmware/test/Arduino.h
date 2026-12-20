#include <cctype>
#include <string>
#include <cstdio>
typedef unsigned char byte;
enum { A0=14, A1=15, HIGH=1, LOW=0, OUTPUT=1, INPUT=0 };
struct String { std::string s; String(){} String(const char*c):s(c){} String(int v):s(std::to_string(v)){}
  void trim(){ size_t a=s.find_first_not_of(" \r\n\t"), b=s.find_last_not_of(" \r\n\t"); s = a==std::string::npos? "" : s.substr(a,b-a+1);} 
  unsigned length() const {return s.size();} String& operator+=(char c){s+=c;return *this;} String& operator+=(const char*c){s+=c;return *this;} String& operator+=(const String&o){s+=o.s;return *this;}
  bool operator==(const char*c) const {return s==c;} void toUpperCase(){for(auto&ch:s) ch=toupper(ch);} };
inline String operator+(const String&a,const String&b){String r;r.s=a.s+b.s;return r;}
inline String operator+(const char*a,const String&b){String r;r.s=std::string(a)+b.s;return r;}
inline String operator+(const String&a,const char*b){String r;r.s=a.s+b;return r;}
static int pinstate[20]; static int analogv[20]; static unsigned long now_ms=0;
inline void pinMode(int,int){} inline void digitalWrite(int p,int v){pinstate[p]=v;} inline int analogRead(int p){return analogv[p];}
inline unsigned long millis(){return now_ms;}
struct SerialT { std::string in, out; void begin(int){} void print(const String&x){out+=x.s;} void println(const String&x,int){out+=x.s;} void println(const String&x){out+=x.s+"\n";} void println(const char*x){out+=std::string(x)+"\n";} void print(int v){out+=std::to_string(v);} void println(int v){out+=std::to_string(v)+"\n";} void print(const char*x){out+=x;}
  int available(){return in.size();} char read(){char c=in[0]; in.erase(0,1); return c;} };
static SerialT Serial;
