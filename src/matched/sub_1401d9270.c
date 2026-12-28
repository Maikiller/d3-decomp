extern char *g;
void F(void*);
int f(char *s) {
  if (s && *(int*)(s+0xe498) != -1) {
    if (*(unsigned*)(s+0xd994) > *(unsigned*)(g+0x54)) return 0;
    F(s);
  }
  return 1;
}
