// flags: /O2 /TP /GS-
struct O; extern "C" O* g(void*); extern "C" void h(O*,int,int);
static __forceinline void w(O* o){ h(o,0,1); }
extern "C" void sub_1405150f0(char* p){ w(g(p+0xc68)); }
