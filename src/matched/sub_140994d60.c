extern void *sub_1409a3de0(void);
extern void *sub_1409301c0(void);
void sub_140994d60(char *p)
{
    *(void **)(p + 0x18) = sub_1409a3de0();
    *(void **)(p + 0x20) = sub_1409301c0();
}
