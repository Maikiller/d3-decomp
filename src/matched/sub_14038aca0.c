void f(char *s, char *a) {
  int i = (*(int(**)(void*))(*(char**)s + 0x330))(s);
  void *o = *(void**)(s + (long long)i * 0x30a0 + 0x908);
  (*(void(**)(void*, void*, void*))(*(char**)o + 0x178))(o, *(void**)(a + 0x18), *(void**)(*(char**)(s + 0xd8) + 0x18));
}
