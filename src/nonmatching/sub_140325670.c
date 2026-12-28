extern void *vt_1410453e0[];
extern void *vt_140fea7b0[];
extern void sub_140175be0(void *p);
extern void sub_140175470(void *p, int n);
extern void sub_140324b80(char *a, char *b, unsigned char t);
#define P(o) (*(char **)(a + (o)))
#define Q(o) (*(__int64 *)(a + (o)))

void *sub_140325670(char *a, unsigned int flags)
{
    unsigned char t;
    char *s;
    *(void **)a = vt_1410453e0;
    if (Q(0x60) >= 0) {
        sub_140175be0(P(0x50));
        P(0x50) = 0;
    }
    sub_140324b80(P(0x38), P(0x38) + Q(0x40) * 0x28, t);
    if (Q(0x48) >= 0) {
        sub_140175be0(P(0x38));
        P(0x38) = 0;
    }
    s = a + 8;
    *(void **)s = vt_140fea7b0;
    if (*(__int64 *)(s + 0x18) >= 0) {
        sub_140175be0(*(void **)(s + 8));
        *(void **)(s + 8) = 0;
    }
    if (flags & 1)
        sub_140175470(a, 0x78);
    return a;
}
