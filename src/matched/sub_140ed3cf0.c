int sub_1408fd620(char *);

unsigned sub_140ed3cf0(char *p)
{
    if (sub_1408fd620(p) != 6)
        return 0;
    return (*(unsigned __int64 *)(p + 0x18) >> 32) & 0xffffff;
}
