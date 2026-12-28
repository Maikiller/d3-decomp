extern void *sub_1409301c0(void);
extern void *sub_1409a3cf0(void);
void sub_140994d00(char *p)
{
    *(void **)(p + 0x18) = sub_1409301c0();
    *(void **)(p + 0x28) = sub_1409a3cf0();
}
