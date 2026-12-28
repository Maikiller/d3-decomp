struct Key { char data[16]; };
extern "C" int sub_140be8b00(void *, Key *);
extern "C" bool sub_140bc5710(char *p, const Key *src)
{
    Key key = *src;
    return sub_140be8b00(*(void **)(p + 0x10), &key) == 0;
}
