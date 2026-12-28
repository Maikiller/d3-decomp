struct V3 { float x,y,z; };
struct Gs { char p[0x10]; float x,y,z; };
extern Gs G;
V3* xf(Gs*, V3*, void*);
void note(void*, int);
#pragma pack(push,4)
struct Out { float x,y,z; __int64 a; int b; };
#pragma pack(pop)
void f(void* u, char* o, Out* out){
  V3 t;
  V3* r = xf(&G, &t, o+0x94);
  float x = G.x + r->x;
  float y = G.y + r->y;
  float z = G.z + r->z;
  note(*(void**)(o+0xb0), 0x80300);
  out->x = x; out->y = y; out->z = z; out->a = 0; out->b = 0;
}
