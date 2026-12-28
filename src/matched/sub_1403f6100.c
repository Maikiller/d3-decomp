typedef struct A{int p0,p1,v;} A;
extern char* g1;
extern void F(void);
extern int G(int);
extern char D[];
extern void H(int, void*);
void f(A* s){ *(int*)(g1+0x248)=s->v; F(); *(int*)(g1+0x24)=0; H(G(0x122), D); }
