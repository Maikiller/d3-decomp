extern "C" {
unsigned sub_140748da0(void *);
int sub_140af83c0(unsigned);
int sub_1407479a0(void *p)
{
    unsigned n = sub_140748da0(p);
    return n + (n < 0x80 ? 1 : sub_140af83c0(n));
}
}
