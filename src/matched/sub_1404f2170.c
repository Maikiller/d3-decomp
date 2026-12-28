struct Y { Y(); char p[0x10]; int fl; int pad; int v; char q[0xc]; };
struct X { char p[0x10]; int fl; char q[0x54]; Y* y; };
struct S { char p[0x18]; X* x; };
void f(S* s, int v){
  X* x=s->x;
  if(x){
    x->fl|=0x800;
    Y* y=x->y;
    if(!y){ y=new Y; x->y=y; }
    y->fl|=1;
    y->v=v;
  }
}
