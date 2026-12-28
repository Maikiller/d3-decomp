extern "C" void sub_140c31420(void *);
struct Obj { char p[0x10]; void *h; };
struct G { Obj *o; bool on; ~G(); };
G::~G() { if (on) { sub_140c31420(o->h); o->h = 0; } }
