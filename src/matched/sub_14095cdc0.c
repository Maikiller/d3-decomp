extern void *sub_1409301f0(void);
extern void *sub_140961d30(void);
void sub_14095cdc0(char *p)
{
    *(void **)(p + 0x18) = sub_1409301f0();
    *(void **)(p + 0x20) = sub_140961d30();
}
