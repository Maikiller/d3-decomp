struct Str { __int64 p[3]; Str(); Str(const char*); Str(const Str&); ~Str(); const char* c_str(); const char* fmt(const char*, ...); };
Str name(int);
struct A { char p[0x18]; int id; Str get(); };
Str A::get(){
  return Str(Str().fmt("%s", name(id).c_str()));
}
