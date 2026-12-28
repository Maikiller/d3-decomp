inline bool has(char *s, int i) { return (*(unsigned *)(s + 0x10) >> i) & 1; }
extern "C" void sub_140af9260(int, int, void *);
extern "C" void sub_140af93d0(int, __int64, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" void sub_140824eb0(char *self, void *out)
{
    if (*(unsigned char *)(self + 0x10) & 1)
        sub_140af9260(1, *(int *)(self + 0x20), out);
    if (has(self, 1))
        sub_140af93d0(2, *(__int64 *)(self + 0x18), out);
    char **u = (char **)(self + 8);
    if (*u && *(__int64 *)(*u + 8) != 0)
        sub_140b04570(u, out);
}
