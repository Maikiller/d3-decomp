extern "C" void sub_140bb46f0(void *, unsigned);
extern "C" void *sub_140bb4400(char *self, unsigned i)
{
    unsigned n = *(unsigned *)(self + 0x24);
    unsigned c = *(unsigned *)(self + 0x28);
    if (n == c)
        sub_140bb46f0(self, c * 2);
    (*(unsigned **)(self + 0x10))[n] = (*(unsigned **)(self))[i];
    (*(unsigned **)(self))[i] = n;
    long long *r = *(long long **)(self + 0x8) + n;
    ++*(unsigned *)(self + 0x24);
    return r;
}
