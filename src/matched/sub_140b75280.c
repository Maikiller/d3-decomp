typedef unsigned long long u64;
typedef struct { void *a; const char *fmt; char *buf; u64 cap; u64 len; } F;
extern const char g_spec[];
extern const char *fnd(const char *set, int c);
void f(F *f) {
    char *p = f->buf + f->len, *e = f->buf + f->cap;
    const char *s = f->fmt, *q;
    if (s) {
        do {
            char c = *s;
            if (!c) goto stop;
            if (c == '%') {
                c = s[1]; q = s + 1;
                if (c != '%') goto spec;
                if (p < e) *p++ = c;
                s += 2;
            } else {
                if (p < e) *p++ = c;
                s++;
            }
        } while (s);
        goto out;
spec:
        { char c = *q; while (c && !fnd(g_spec, c)) c = *++q; }
        if (*q) f->fmt = q + 1;
        else
stop:
        if (!*s) f->fmt = 0;
    }
out:
    if (!f->fmt) {
        if (p < e) *p++ = ';';
        if (p < e) *p++ = ' ';
    }
    f->len = p - f->buf;
}
