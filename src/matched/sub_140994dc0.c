extern void *sub_1409301c0(void);
extern void *sub_1409a3e10(void);
void sub_140994dc0(char *p)
{
    *(void **)(p + 0x18) = sub_1409301c0();
    *(void **)(p + 0x20) = sub_1409a3e10();
}
