struct A { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void va(); virtual void vb(void*, unsigned, void*, int); };
struct S { unsigned a; int pad; int c; int pad2; A *o; char d[1]; };
void f(void *x, S *s) {
  if (s->c) { s->c++; return; }
  s->o->vb(0, s->a & 0x7fffffff, s->d, 0x810);
  s->c = 1;
}
