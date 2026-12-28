struct S { char p[0xf00]; void (*f)(S *); };
extern "C" void sub_1401fb6a0(S *, const char *, int);
#pragma code_seg(".aux")
static __forceinline void g(S *s, const char *p, int n) { if (p) sub_1401fb6a0(s, p, n); else sub_1401fb6a0(s, "", n); }
#pragma code_seg()
extern "C" void sub_140500960(S *s, const char *p) { if (s->f) s->f(s); else g(s, p, 0); }
