extern "C" void sub_140a82a10(void *);
extern "C" void sub_140175470(void *, int);
extern "C" void *sub_140a82bd0(char *self, unsigned f)
{
    char *b = self - 0x90;
    sub_140a82a10(b);
    if (f & 1)
        sub_140175470(b, 0xb0);
    return b;
}
