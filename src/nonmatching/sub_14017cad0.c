extern int sub_14017c9a0(void *, void *, unsigned, unsigned, int);
int sub_14017cad0(void *a, void *b, unsigned *pos, unsigned n)
{
    if (sub_14017c9a0(a, b, *pos, n, 0x86)) return 0;
    *pos += n;
    return 1;
}
