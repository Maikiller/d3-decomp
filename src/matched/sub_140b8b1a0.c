extern "C" void sub_140b8bb70(void *, unsigned);
extern "C" void *sub_140b8b1a0(char *self, unsigned i)
{
    unsigned n = *(unsigned *)(self + 0x24);
    unsigned c = *(unsigned *)(self + 0x28);
    if (n == c)
        sub_140b8bb70(self, c * 2);
    (*(unsigned **)(self + 0x10))[n] = (*(unsigned **)(self))[i];
    (*(unsigned **)(self))[i] = n;
    long long *r = *(long long **)(self + 0x8) + n;
    ++*(unsigned *)(self + 0x24);
    return r;
}
