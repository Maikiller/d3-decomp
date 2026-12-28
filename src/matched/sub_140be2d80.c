struct A { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void* v4(int,int); };
extern "C" void* sub_140bf5280(void*,void*);
void* sub_140be2d80(A* a, void* b){ void* p = a->v4(0xf8,8); if (!p) return 0; return sub_140bf5280(p,b); }
