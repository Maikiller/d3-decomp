void F(void*);
void f(char *s, int v) {
  int i = (*(int(**)(void*))(*(char**)s + 0x330))(s);
  s += (long long)i * 0x30a0;
  F(s + 0x2e0);
  *(int*)(s + 0x7e4) = v;
}
