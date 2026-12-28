struct A { virtual void v0(); virtual void v1(); virtual void Release(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void va(); virtual void vb(); virtual void Free(); };
struct S { char p[8]; int c; int d; A *o; void *m; };
void D(void*, unsigned long long);
void f(void *x, S *s) {
  A *o = s->o;
  if (s->m) { o->Free(); s->m = 0; s->c = 0; }
  if (o) o->Release();
  D(s, 0x20);
}
