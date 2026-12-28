extern "C" {
unsigned sub_1409c0a00(void *);
int sub_140af83c0(unsigned);
int sub_1409bf110(void *p)
{
    unsigned n = sub_1409c0a00(p);
    return n + (n < 0x80 ? 1 : sub_140af83c0(n));
}
}
