// flags: /O2 /TP /GS-
extern "C" __declspec(dllimport) void d(void*);
struct S{ void* a; void* b; void* c; };
extern "C" void sub_140c34aa0(S* s){ d(s->a); s->a=0; s->c=0; s->b=0; }
