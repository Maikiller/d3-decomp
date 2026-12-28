struct A { char p[0x118]; int v[1]; }; struct T { char p[0x20]; struct A *a; };
struct T *sub_1403a1270(void);
int sub_140397af0(int i) { __int64 n = i; if (i == -1) return i; return sub_1403a1270()->a->v[n]; }
