extern "C" void sub_140c2c520(void *);
struct Obj { char p[0x48]; void *h; };
struct G { Obj *o; bool on; ~G(); };
G::~G() { if (on) { sub_140c2c520(o->h); o->h = 0; } }
