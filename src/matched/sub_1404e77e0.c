struct V { int x; float y, z; unsigned int c; };
struct P { int x; float y; };
struct O { int n; V* v; };
int f(O* o, P* p, float z, unsigned char* c){
  int n = o->n;
  if (n >= 0x100) return 0;
  unsigned int col = ((((c[3] << 8) | c[0]) << 8 | c[1]) << 8) | c[2];
  V* v = &o->v[n*3];
  v[0].x = p[0].x; v[0].y = p[0].y; v[0].z = z; v[0].c = col;
  v[1].x = p[1].x; v[1].y = p[1].y; v[1].z = z; v[1].c = col;
  v[2].x = p[2].x; v[2].y = p[2].y; v[2].z = z; v[2].c = col;
  o->n++;
  return 1;
}
