extern void *sub_1401757a0(int n, int a, __int64 x, int z);
extern void sub_1401754a0(void *d, const void *s, int n);
extern void *sub_1406de960(void *p, void *h, int a, const char *f, int line, __int64 x, __int64 y);

typedef struct { void *p0; char *p8; __int64 x10; __int64 f18; } S;
typedef struct { unsigned int off; int size; } H;

void *sub_140733a40(S *s, H *h, int a, const char *f, int line, __int64 x)
{
    if (s->p0) {
        if (s->p8) {
            int n = h->size;
            if ((unsigned)(n - 1) <= 0xfffffffdu) {
                void *p = sub_1401757a0(n, a, s->f18, 0);
                sub_1401754a0(p, s->p8 + h->off, h->size);
                return p;
            }
            return 0;
        }
        return sub_1406de960(s->p0, h, a, f, line, x, s->f18);
    }
    return s->p8 + h->off;
}
