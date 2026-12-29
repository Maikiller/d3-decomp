extern "C" void sub_1409390a0(void *, void *);
extern "C" void sub_1409390e0(void *, void *);
extern "C" char *sub_140ece250(char *first, char *last, char *dest)
{
    for (; first != last; dest += 0x48, first += 0x48) {
        sub_1409390a0(dest, first);
        sub_1409390e0(dest + 0x20, first + 0x20);
    }
    return dest;
}
