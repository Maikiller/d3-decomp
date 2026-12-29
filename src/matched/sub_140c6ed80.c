extern "C" bool sub_140c6f110(void *);
struct S { void *p; bool f() { if (p && !sub_140c6f110(p)) return false; return true; } };
extern "C" bool sub_140c6ed80(S *s) { return s->f(); }
