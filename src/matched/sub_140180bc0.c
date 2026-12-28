struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int f6(); };
struct S { void *pad0; char *base; unsigned __int64 size; char pad[0x58-0x18]; I *i;
  __forceinline bool in(char *p) const { return p >= base && p <= base + 0x20 + size; } };
int s(S *t, char *p) { return (t->i && t->i->f6()) || t->in(p); }
