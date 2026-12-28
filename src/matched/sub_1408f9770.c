extern void *g1, *g2;
void *F(void*, int, int);
void G(void*, void**);
int H(int);
int f(void *a, int x) {
  void *q, *r, *p;
  p = F(g1, x, 0);
  int id = *(int*)((char*)p + 0xc);
  G(g2, &p);
  if (id == -1) return H(0x4a5);
  return id;
}
