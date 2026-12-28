typedef long long i64;
extern i64 slen(const char *s);
extern char cmp(const char *a, const char *b, i64 n);
template<class T> inline const T &mx_(const T &a, const T &b) { return a < b ? b : a; }
const char *f(const char *h, const char *nd, i64 n) {
    i64 nl;
    if (!*nd) return h;
    nl = slen(nd);
    n = mx_<i64>(0, n - nl + 1);
    while (*h && n > 0) {
        if (cmp(h, nd, nl)) return h;
        h++; n--;
    }
    return 0;
}
