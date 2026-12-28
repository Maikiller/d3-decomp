extern "C" void sub_140ad0c20(void*);
extern "C" char g_1410892b0, g_141162178;
struct B0 { void* vt; B0(){ vt=&g_1410892b0; } ~B0(); };
struct B1 : B0 { B1(){ vt=&g_141162178; } };
struct Str { char* p; __int64 size; unsigned __int64 cap; char buf[0x10]; Str(){ size=0; p=buf; cap=0x800000000000000f; buf[0]=0; } ~Str(); };
struct S : B1 { Str s; S(); };
S::S(){ sub_140ad0c20(this); }
