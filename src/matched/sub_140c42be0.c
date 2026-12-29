void sub_140c42f40(void *, char *, bool, int, int, void *);

void sub_140c42be0(char *p, unsigned char value)
{
    sub_140c42f40(*(void **)(p + 0x20), p, true, 7, value, 0);
}
