extern "C" {
unsigned sub_1409c0ae0(void *);
int sub_140af83c0(unsigned);
int sub_1409bf140(void *p)
{
    unsigned n = sub_1409c0ae0(p);
    return n + (n < 0x80 ? 1 : sub_140af83c0(n));
}
}
