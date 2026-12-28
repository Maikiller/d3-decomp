extern "C" void sub_140ac47e0(void *);
extern "C" void sub_140175470(void *, int);
extern "C" void *sub_140ac4880(char *self, unsigned f)
{
    char *b = self - 0x78;
    sub_140ac47e0(b);
    if (f & 1)
        sub_140175470(b, 0x98);
    return b;
}
