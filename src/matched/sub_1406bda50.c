// flags: /O2 /TP /GS-
struct E{ char p[40]; }; struct V{ E* d; long long n; }; extern "C" unsigned char g(E*,E*,int);
extern "C" int sub_1406bda50(V* v){ return g(v->d, v->d + v->n, 0); }
