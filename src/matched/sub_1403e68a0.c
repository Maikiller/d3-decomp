extern char D[];
extern void F(void*);
extern void G(void*);
extern void H(void*, int, void*);
extern void I(void*, int);
typedef struct A{int p[3]; int v;} A;
void f(void* a, A* b){ F(D); G(D); H(D,b->v,a); I(D,0x3c); }
