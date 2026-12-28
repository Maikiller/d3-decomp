#pragma code_seg(".x")
struct E { __int64 k; unsigned s; };
__forceinline bool lt(const E *a, const E *b) { return a->k < b->k || !(a->k > b->k) && a->s < b->s; }
template<class T> __forceinline void sw(T &a, T &b) { T t = a; a = b; b = t; }
#pragma code_seg()
void f(E *a, E *b, E *c) { if (lt(b, a)) { sw(b->k, a->k); sw(b->s, a->s); } if (lt(c, b)) { sw(c->k, b->k); sw(c->s, b->s); if (lt(b, a)) { sw(b->k, a->k); sw(b->s, a->s); } } }
