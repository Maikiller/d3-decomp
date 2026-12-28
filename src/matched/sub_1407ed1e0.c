typedef __int64 i64;
struct VT; struct O { struct VT* vt; };
struct VT { void* f[5]; void (*f28)(struct O*, void*, void*, i64, void*, void*, int, void*); };
void sub_1407ed1e0(struct O* o, void* b, void* c, void* d, void* e, int f, void* g){ o->vt->f28(o,b,c,0,d,e,f,g); }
