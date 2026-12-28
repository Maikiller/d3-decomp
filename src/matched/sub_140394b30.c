int bpp(int);
void* g(int,int,int,int);
__forceinline int isc(int fmt){ switch (fmt) { case 9: case 10: case 11: case 12: case 43: return 1; } return 0; }
int f(void* u, int** out, int fmt, unsigned int w, int a5, int a6){
  unsigned int sz = bpp(fmt) * w;
  unsigned int p = sz;
  int c = isc(fmt);
  if (c) p = sz >> 2;
  int* m = (int*)g(p*a5*a6+4, 4, 0, 0);
  *out = m;
  *m = p;
  return 1;
}
