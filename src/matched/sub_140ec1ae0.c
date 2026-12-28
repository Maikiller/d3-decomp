extern "C" void sub_140ec1a00(void *);
extern "C" void sub_140175470(void *, int);
extern "C" void *sub_140ec1ae0(char *self, unsigned f)
{
    char *b = self - 0x78;
    sub_140ec1a00(b);
    if (f & 1)
        sub_140175470(b, 0x98);
    return b;
}
