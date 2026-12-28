// flags: /O2 /TP /GS-
extern "C" __declspec(dllimport) void d(void*);
struct S{ char p[0x20]; void* a; };
extern "C" void sub_140c3c810(S* s){ if(s){ d(s->a); d(s); } }
