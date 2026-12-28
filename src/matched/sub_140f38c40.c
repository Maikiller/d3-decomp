struct V { virtual ~V(); };
struct O { char p[0x18]; V* a; char q[8]; V* b; V* c; };
extern "C" O* g_141872ab0;
extern "C" void sub_140f38c40(O* o) { if (o != g_141872ab0) { if (o->a) delete o->a; if (o->b) delete o->b; if (o->c) delete o->c; } }
