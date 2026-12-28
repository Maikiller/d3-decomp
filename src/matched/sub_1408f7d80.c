float F(void*,int);
struct V { float x,y,z,w; };
void G(struct V*, unsigned*, int, int);
void f(void* u, void* a, float* m, int n){ if(n){ struct V v; unsigned c; float w=F(*(void**)((char*)a+0xb0),0x80000); v.x=m[4]; v.y=m[5]; v.z=m[6]; v.w=w; c=0xff7fff3f; G(&v,&c,3,0); } }
