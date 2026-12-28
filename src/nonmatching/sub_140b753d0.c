typedef unsigned long long u64;
typedef long long i64;
typedef struct { void *a; const char *fmt; } F;
extern void lit(F *f);
extern u64 hex(u64 v, char *out);
extern u64 dec(u64 v, char *out);
extern void put(F *f, const char *s, u64 n);
void f(F *f, i64 v, const char *s) {
    char t[64] = {0};
    u64 n = 0;
    lit(f);
    if (f->fmt) {
        char c = f->fmt[-1];
        if (c == 'x') {
            if (v < 0) { t[0] = '-'; n = hex(-v, t + 1) + 1; }
            else n = hex(v, t);
            goto emit;
        }
        if (c == 's' && s) {
            u64 k = 0;
            while (s[k]) k++;
            put(f, s, k);
            goto emit;
        }
    }
    if (v < 0) { t[0] = '-'; n = dec(-v, t + 1) + 1; }
    else n = dec(v, t);
emit:
    put(f, t, n);
}
