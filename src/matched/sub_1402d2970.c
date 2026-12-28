extern void *vt_141041130[];
extern void *vt_140fea7b0[];
extern void sub_140175be0(void *p);
extern void sub_140175470(void *p, int n);
extern void sub_1402d3950(char *a);
extern void sub_1402d3b10(char *a);
extern void sub_1402d3a60(char *a);
extern void sub_1401ff7f0(char *a);
extern void sub_140851b70(char *a);
extern void sub_1408615d0(char *a);
extern void sub_140851c90(char *a);

void *sub_1402d2970(char *a, unsigned int flags)
{
    char *s;
    *(void **)a = vt_141041130;
    sub_1402d3950(a);
    sub_1402d3b10(a);
    sub_1402d3a60(a);
    sub_1401ff7f0(a + 0x200);
    sub_140851b70(a + 0xc8);
    sub_1408615d0(a + 0x88);
    sub_140851c90(a + 0x58);
    if (*(__int64 *)(a + 0x48) >= 0) {
        sub_140175be0(*(void **)(a + 0x38));
        *(void **)(a + 0x38) = 0;
    }
    s = a + 8;
    *(void **)s = vt_140fea7b0;
    if (*(__int64 *)(s + 0x18) >= 0) {
        sub_140175be0(*(void **)(s + 8));
        *(void **)(s + 8) = 0;
    }
    if (flags & 1)
        sub_140175470(a, 0x220);
    return a;
}
