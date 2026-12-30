extern void sub_1401ba4e0(char *, __int64, char *);
void sub_140548d00(char *p, char *q, int n) {
    if (p+0x210 != q) sub_1401ba4e0(p+0x210, *(__int64 *)q, q+8);
    *(int *)(p+0x418) = n;
}
