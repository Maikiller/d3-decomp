struct sub_140179280 { sub_140179280(); ~sub_140179280(); void *vt; char d[0xa0]; };
extern "C" void *g_140fce258[];
struct W { void *p; W(void *x) : p(x) {} };
struct M { void sub_140178fd0(const W &); M(void *x) { sub_140178fd0(x); } char d[8]; };
struct sub_140179760 : sub_140179280 { M m; sub_140179760(void *b, void *c, void *x); void sub_14017b6b0(void *, void *); };
sub_140179760::sub_140179760(void *b, void *c, void *x) : m((vt = g_140fce258, x)) { sub_14017b6b0(b, c); }
