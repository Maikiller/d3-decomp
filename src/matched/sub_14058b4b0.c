typedef struct A{int p0,p1,id,a,b;} A;
typedef struct B{int p[4];int x,y;} B;
extern B* F(int,int);
extern int G(int);
extern void H(void);
void f(A* s){ B* r=F(s->id,-1); if(r){ r->x=G(s->a); r->y=s->b; } H(); }
