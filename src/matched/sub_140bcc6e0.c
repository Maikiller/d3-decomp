// flags: /O2 /GS-
typedef struct Obj { void (**vt)(struct Obj*, int); } Obj;
typedef struct { char pad[0x58]; Obj* p; } S;
void sub_140bcc6e0(S* s){ if (s->p) { s->p->vt[0](s->p, 0); s->p = 0; } }
