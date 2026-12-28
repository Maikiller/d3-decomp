extern "C" void sub_140538410(void *);
extern "C" void sub_140175470(void *, int);
extern "C" void *sub_1405385d0(char *self, unsigned f)
{
    char *b = self - 0x80;
    sub_140538410(b);
    if (f & 1)
        sub_140175470(b, 0xa0);
    return b;
}
