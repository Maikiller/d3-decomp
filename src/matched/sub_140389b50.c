struct E { char p[0x220]; char *q; char r[0x238-0x228]; };
void f(char *s, char *a, int i) {
  char *o = *(char**)(*(char**)(a + 0x20) + (long long)i * 0x238 + 0x220);
  void *m = *(void**)(o + 0x690);
  if (m) {
    *(void**)(s + 0x5f0) = *(void**)(o + 0x110);
    if (m != *(void**)(s + 0x598)) {
      *(void**)(s + 0x598) = m;
      void *t = *(void**)(s + 0x4c8);
      (*(void(**)(void*, void*))(*(char**)t + 0x2e0))(t, m);
    }
  }
}
