extern "C" {
unsigned sub_140b08f80(void *);
int sub_140af83c0(unsigned);
int sub_140b07840(void *p)
{
    unsigned n = sub_140b08f80(p);
    return n + (n < 0x80 ? 1 : sub_140af83c0(n));
}
}
