typedef struct B { char p[0x18]; int f18,f1c,f20; } B;
typedef struct A { void (**vt)(struct A*,void*,int,int,int); } A;
extern void G(A*,float,int);
void f(A* a,B* b){ a->vt[2](a,(char*)b+0xc,b->f18|0x20,b->f1c,b->f20); G(a,0.0f,2); }
