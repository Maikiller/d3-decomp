extern void *sub_1409a3d20(void);
extern void *sub_1409301c0(void);
void sub_140994d30(char *p)
{
    *(void **)(p + 0x18) = sub_1409a3d20();
    *(void **)(p + 0x20) = sub_1409301c0();
}
