extern void *vt_141044060[];
extern void *vt_140fea7b0[];
extern void sub_140175be0(void *p);
extern void sub_140175470(void *p, int n);
extern void sub_140323390(char *a);
extern void sub_140323330(char *a);
extern void sub_140843330(char *a);

void *sub_14031f7a0(char *a, unsigned int flags)
{
    char *s;
    *(void **)a = vt_141044060;
    sub_140323390(a);
    sub_140323330(a);
    if (*(__int64 *)(a + 0x6650) >= 0) {
        sub_140175be0(*(void **)(a + 0x6640));
        *(void **)(a + 0x6640) = 0;
    }
    sub_140843330(a + 0x6610);
    s = a + 8;
    *(void **)s = vt_140fea7b0;
    if (*(__int64 *)(s + 0x18) >= 0) {
        sub_140175be0(*(void **)(s + 8));
        *(void **)(s + 8) = 0;
    }
    if (flags & 1)
        sub_140175470(a, 0x6658);
    return a;
}
