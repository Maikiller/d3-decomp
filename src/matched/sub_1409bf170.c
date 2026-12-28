extern "C" {
unsigned sub_1409c0bc0(void *);
int sub_140af83c0(unsigned);
int sub_1409bf170(void *p)
{
    unsigned n = sub_1409c0bc0(p);
    return n + (n < 0x80 ? 1 : sub_140af83c0(n));
}
}
