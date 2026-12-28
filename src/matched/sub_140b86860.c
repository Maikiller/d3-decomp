typedef unsigned __int64 u64;
struct A{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void *alloc(u64*,u64,u64); virtual void v4(); virtual void v5(); virtual void v6(); virtual void release(void*); };
struct V{ A *a; void *d; unsigned n, cap; };
extern "C" void *sub_140b85ec0(void*,void*,unsigned);
extern "C" void sub_140b86860(V *v, unsigned n){ u64 got; void *p = sub_140b85ec0(v->a->alloc(&got,(u64)n*4,4), v->d, v->n); v->a->release(v->d); v->d=p; v->cap=(unsigned)(got>>2); }
