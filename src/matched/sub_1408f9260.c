struct V { float x,y,z; };
struct R { float a[4]; struct V v; float w; };
struct O { struct V p; float s[3]; };
extern char g1[];
void F(void*,void*,void*);
void f(void* a, char* b, struct O* o){ struct R r; F(g1, &r, b+0x84); o->p.x=r.v.x; o->p.y=r.v.y; o->p.z=r.v.z; o->s[0]=1.5f; o->s[1]=1.5f; o->s[2]=1.5f; }
