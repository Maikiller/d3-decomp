typedef unsigned long long u64;
typedef struct { const unsigned char *hdr, *data, *end; unsigned char cls, tag, cons; } T;
const unsigned char *f(T *t, const unsigned char *p, const unsigned char *end) {
    unsigned char b, cons, n; u64 len;
    if (!p || !end || p >= end || !*p || (u64)(end - p) > 0x40000) return 0;
    t->hdr = p;
    b = *p++;
    cons = (b >> 5) & 1;
    t->cons = cons;
    t->cls = b >> 6;
    b &= 0x1f;
    if (b == 0x1f) return 0;
    t->tag = b;
    if (p >= end) return 0;
    n = *p++;
    if (!(n & 0x80)) len = n;
    else {
        n &= 0x7f;
        if (!n) {
            T s;
            if (!cons) return 0;
            t->data = p;
            while (p < end) {
                if (!*p) { t->end = p; return p + 1; }
                p = f(&s, p, end);
                if (!p) return 0;
            }
            return 0;
        }
        if (n > (u64)(end - p)) return 0;
        len = 0;
        do {
            if (len & 0xff000000) return 0;
            len = (len << 8) | *p++;
        } while (--n);
    }
    if (len > (u64)(end - p)) return 0;
    t->data = p;
    t->end = p + len;
    return p + len;
}
