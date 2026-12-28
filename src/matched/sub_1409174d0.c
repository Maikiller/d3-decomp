struct I{ virtual void v0(); virtual void v1(); virtual void *get(void*); };
extern "C" void sub_140914810(void*,void*);
extern "C" void sub_1409174d0(I *a, void *b, void *c){ void *p=a->get(b); if(p) sub_140914810(p,c); }
