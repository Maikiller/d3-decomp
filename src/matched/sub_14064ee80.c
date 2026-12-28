// flags: /O2 /TP /GS-
struct V{ void* a; void* b; }; extern "C" void g(void*,void*,void*);
extern "C" void* sub_14064ee80(void* x,void* r,V* v){ g(r,v->a,v->b); return r; }
