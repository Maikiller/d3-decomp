struct Key { char data[16]; };
extern "C" int sub_140be5d80(void *, Key *);
extern "C" bool sub_140b96cc0(char *p, const Key *src)
{
    Key key = *src;
    return sub_140be5d80(*(void **)(p + 0x38), &key) == 0;
}
