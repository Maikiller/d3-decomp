int sub_140ed71e0(unsigned char c)
{
    int r;
    if ((c & 0xf8) == 0xf0) return 4;
    if ((c & 0xf0) == 0xe0) return 3;
    r = 1;
    if ((c & 0xe0) == 0xc0) r = 2;
    return r;
}
