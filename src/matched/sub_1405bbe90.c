typedef struct A{int p0,p1,id,a,b,c;} A;
typedef struct B{char p[0x60];int a,b,c;} B;
extern B* F(int);
void f(A* s){ B* r=F(s->id); if(r){ r->a=s->a; r->b=s->b; r->c=s->c; } }
