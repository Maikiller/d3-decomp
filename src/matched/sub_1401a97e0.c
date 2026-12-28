void sub_1401754a0(void *, const void *, size_t);
void sub_1401a97e0(unsigned short *dst, const void *src, unsigned n, unsigned *pos)
{
    sub_1401754a0(dst + *pos, src, 2ULL * n);
    *pos += n;
}
