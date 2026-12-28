struct E { int v; char p[12]; };
extern E tbl[];
void* g(int,int,int,int);
int f(void* u, int fmt, void** out, int n, void* a5, void* a6, void* a7, int* st){
  n *= tbl[fmt].v;
  *out = g(n, 4, 0, 0);
  *st = 0;
  return 1;
}
