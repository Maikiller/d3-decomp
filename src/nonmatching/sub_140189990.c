typedef struct { int v; int pad; void *p; } E;
template<class T> inline const T &mn_(const T &a, const T &b) { return b < a ? b : a; }
template<class T> inline const T &mx_(const T &a, const T &b) { return a < b ? b : a; }
int f(int *mn, int *mx, const E *e) {
    unsigned long long i;
    if (!e) return 0;
    *mn = 0x7fffffff;
    *mx = 0x80000000;
    for (i = 0; e[i].p; i++) {
        *mn = mn_(e[i].v, *mn);
        *mx = mx_(e[i].v, *mx);
    }
    return *mn <= *mx;
}
