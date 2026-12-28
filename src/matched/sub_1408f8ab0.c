struct V{int x,y,z;}; struct I{char p[0x10]; V v;}; struct O{V v; float f;}; struct T{char p[0xa4]; int id;};
float F(int);
void f(void*a,T*t,I*s,O*o){float r=F(t->id); o->v.x=s->v.x; o->v.y=s->v.y; o->v.z=s->v.z; o->f=r;}
