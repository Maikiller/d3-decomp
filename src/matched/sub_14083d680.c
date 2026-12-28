extern void sub_140175490(void *p, int n);
extern void sub_1408f51a0(void *p);

void sub_14083d680(void *a, char *s)
{
    char *q, *r;
    sub_140175490(s, 0xc8);
    *(__int64 *)(s + 0xc) = 0;
    sub_1408f51a0(s + 0x18);
    *(__int64 *)(s + 0x50) = 0;
    q = s + 0x58;
    *(__int64 *)q = 0;
    r = q + 0x10;
    *(__int64 *)r = 0;
    *(__int64 *)(r + 0x10) = 0;
    *(__int64 *)r = 0;
    *(int *)(r + 8) = 0;
    *(int *)(r + 0xc) = 0x20201;
    *(__int64 *)(r + 0x10) = 0;
    *(int *)(r + 0x18) = 0x600df00d;
    *(__int64 *)q = 0;
    *(int *)(q + 8) = 0;
    *(int *)(q + 0x30) = 1;
    *(int *)(s + 0xa8) = 0;
    *(int *)(s + 0xac) = -1;
    *(int *)(s + 0xb0) = 0;
}
