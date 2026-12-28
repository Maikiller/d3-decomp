struct Str { char b[0x28]; };
typedef struct N { struct N *next; const char *a; __int64 alen; char pad[0x18]; const char *b; __int64 blen; } N;
typedef struct E { void *next; char s0[0x28]; char s1[0x28]; } E;
typedef struct { unsigned __int64 n; void **p; __int64 x10; int x18; } T;
extern void sub_140226240(T *t);
extern void *sub_140175bf0(int sz, const char *f, int line);
extern void sub_14017b820(void *d, const char *s, __int64 len);
extern const char byte_140fcd0f0[];
typedef struct { unsigned __int64 n; N **p; __int64 x10; int x18; } Src;

T *sub_140223c90(T *d, Src *s)
{
    unsigned __int64 i;
    d->n = s->n;
    d->x10 = s->x10;
    d->p = 0;
    d->x18 = s->x18;
    sub_140226240(d);
    if (s->p) {
        for (i = 0; i < d->n; i++) {
            void **tab = d->p;
            N *n = s->p[i];
            while (n) {
                E *e = (E *)sub_140175bf0(0x58, byte_140fcd0f0, 0x34);
                e->next = tab[i];
                sub_14017b820(e->s0, n->a, n->alen);
                sub_14017b820(e->s1, n->b, n->blen);
                tab[i] = e;
                n = n->next;
            }
        }
    }
    return d;
}
