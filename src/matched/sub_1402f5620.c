extern "C" void sub_1402a3150(void *, void *);
extern "C" void sub_14017dba0(void *, void *);
extern "C" char *sub_1402f5620(char *first, char *last, char *dest)
{
    for (; first != last; dest += 0x2e8, first += 0x2e8) {
        sub_1402a3150(dest, first);
        sub_14017dba0(dest + 0x2d0, first + 0x2d0);
    }
    return dest;
}
