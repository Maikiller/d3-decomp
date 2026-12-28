extern "C" {
unsigned sub_1409c0700(void *);
int sub_140af83c0(unsigned);
int sub_1409bf0b0(void *p)
{
    unsigned n = sub_1409c0700(p);
    return n + (n < 0x80 ? 1 : sub_140af83c0(n));
}
}
