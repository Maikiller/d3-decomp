typedef unsigned long long u64;
typedef struct { char *d; u64 cap; u64 len; } B;
void f(B *b, int v, int w) {
    char t[32]; char *p = t + 31; int n;
    *p = 0;
    do { *--p = (char)(v % 10) + '0'; v /= 10; } while (v);
    n = (int)(t + 31 - p);
    if (n < w) {
        u64 k = (unsigned)(w - n);
        do { if (b->len < b->cap) b->d[b->len] = '0'; b->len++; } while (--k);
    }
    while (*p) { char c = *p++; if (b->len < b->cap) b->d[b->len] = c; b->len++; }
}
