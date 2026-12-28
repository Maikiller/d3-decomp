struct P { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual int v12(); };
struct O { int a, b; unsigned int c; int pad; P* p; void* x18; };
void f(void*, O* o){
  unsigned int c = o->c;
  if (c > 1) { o->c = c - 1; }
  else if (!o->p->v12()) { o->x18 = 0; o->c = 0; }
}
