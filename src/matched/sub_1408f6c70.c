struct V { float x,y,z; };
struct O { V* Tr(V*, const V*); };
extern O g1;
extern V g2;
__forceinline V Add(const V& a, const V& b){ V t; t.x=a.x+b.x; t.y=a.y+b.y; t.z=a.z+b.z; return t; }
struct Out { V p; V e; };
static __forceinline void Set(Out* o, const V& p, float e){ o->e.x=e; o->e.y=e; o->p=p; o->e.z=e; }
void f(void* u, char* a, Out* out){
  V r;
  V* q=g1.Tr(&r,(V*)(a+0x94));
  float x=g2.x+q->x, y=g2.y+q->y, z=g2.z+q->z;
  out->e.x=0.5f; out->e.y=0.5f;
  out->p.x=x; out->p.y=y; out->p.z=z;
  out->e.z=0.5f;
}
