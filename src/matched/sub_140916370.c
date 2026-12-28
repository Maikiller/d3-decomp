struct I{ virtual void v0(); virtual void v1(); virtual void *get(void*); };
extern "C" void sub_140910e40(void*,void*);
extern "C" void sub_140916370(I *a, void *b, void *c){ void *p=a->get(b); if(p) sub_140910e40(p,c); }
