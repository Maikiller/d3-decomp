struct S; typedef int (*fn)(S*);
struct S{ void**vt; };
void G(S*);
void f(S*s, unsigned i, void*v){
  int k=(*(fn*)((char*)s->vt+0x330))(s);
  ((void**)((char*)s+0x930))[(__int64)k*0x614+i]=v;
  G(s);
}
