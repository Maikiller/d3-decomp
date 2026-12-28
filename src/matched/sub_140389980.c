struct O; typedef void (*Fn)(struct O*,int,void*,unsigned);
struct VT { Fn fn[0x100]; };
struct O { struct VT* vt; };
struct A { int type; unsigned lim; int pad; int arg; };
void f(char* s, struct A* a, void* u, unsigned v){ if(*(void**)(s+0x5f8)){ unsigned m=v<a->lim?v:a->lim; struct O* o;
 switch(a->type){ case 0: o=*(struct O**)(s+0x4c8); o->vt->fn[0x368/8](o,a->arg,u,m); break; case 1: o=*(struct O**)(s+0x4c8); o->vt->fn[0x378/8](o,a->arg,u,m); break; case 2: o=*(struct O**)(s+0x4c8); o->vt->fn[0x388/8](o,a->arg,u,m); break; } } }
