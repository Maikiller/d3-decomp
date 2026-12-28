extern "C" void sub_1403ed140(void*); extern "C" void sub_140751cd0(void*);
extern "C" char g_1410892b0, g_141089318, g_141137128;
struct B0 { void* vt; B0(){ vt=&g_1410892b0; } ~B0(); };
struct B1 : B0 { B1(){ vt=&g_141089318; } };
struct B2 : B1 { B2(){ vt=&g_141137128; } };
struct M { M(){ sub_1403ed140(this); } ~M(); char c[0x10]; };
struct S : B2 { M m; __int64 a,b; __int64 pad; __int64 c,d; int e; S(); };
S::S() { a=0; b=0; c=0; d=0; e=0; sub_140751cd0(this); }
