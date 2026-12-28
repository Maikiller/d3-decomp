typedef unsigned u32;
typedef unsigned long long u64;
extern char *f32(u32 v, char *p);
extern const char d2[];
char *f(u64 v, char *p) {
    u64 hi; u32 r, q;
    if ((u32)v == v) return f32((u32)v, p);
    hi = v / 1000000000;
    p = f(hi, p);
    r = (u32)v - (u32)hi * 1000000000;
    q = r / 10000000; p[0] = d2[q*2]; p[1] = d2[q*2+1]; r -= q * 10000000;
    q = r / 100000; p[2] = d2[q*2]; p[3] = d2[q*2+1]; r -= q * 100000;
    q = r / 1000; p[4] = d2[q*2]; p[5] = d2[q*2+1]; r -= q * 1000;
    q = r / 10; p[6] = d2[q*2]; p[7] = d2[q*2+1]; r -= q * 10;
    p[8] = (char)r + '0';
    p[9] = 0;
    return p + 9;
}
