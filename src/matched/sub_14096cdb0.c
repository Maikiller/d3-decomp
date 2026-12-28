extern char *g_141808a80;
void sub_140af9460(int, void *, void *);
void sub_140af9630(int, __int64, void *);
void sub_140b04570(void *, void *);
void sub_14096cdb0(char *p, void *out)
{
    unsigned *bits = (unsigned *)(p + 0x10);
    if (*bits & 1) {
        void *v = *(void **)(p + 0x18);
        sub_140af9460(1, v ? v : *(void **)(g_141808a80 + 0x18), out);
    }
    unsigned char second = (*bits >> 1) & 1;
    if (second)
        sub_140af9630(2, *(__int64 *)(p + 0x20), out);
    unsigned char third = (*bits >> 2) & 1;
    if (third)
        sub_140af9630(3, *(__int64 *)(p + 0x28), out);
    char *data = *(char **)(p + 0x8);
    if (data && *(__int64 *)(data + 0x8))
        sub_140b04570(p + 0x8, out);
}
