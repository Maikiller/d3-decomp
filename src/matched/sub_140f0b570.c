struct V { virtual ~V(); };
struct O { char p[0x18]; V* a; char q[8]; V* b; V* c; };
extern "C" O* g_1418721c8;
extern "C" void sub_140f0b570(O* o) { if (o != g_1418721c8) { if (o->a) delete o->a; if (o->b) delete o->b; if (o->c) delete o->c; } }
