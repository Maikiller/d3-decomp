struct R { int l, t, r, b; };
struct X { int x, y, w, h; };
extern char G[];
int ok(void*);
struct W { void draw(R*, R*, unsigned char); };
W* get(void*);
void f(void* u, X* a, X* b, unsigned char fl){
  if (ok(G)) {
    R ra, rb;
    ra.l = a->x; ra.t = a->y; ra.r = a->w + a->x; ra.b = a->h + a->y;
    rb.l = b->x; rb.t = b->y; rb.r = b->x + b->w; rb.b = b->h + b->y;
    get(G)->draw(&ra, &rb, fl);
  }
}
