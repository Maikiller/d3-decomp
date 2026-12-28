extern void *sub_1409301c0(void);
void sub_14092f7a0(char *p)
{
    *(void **)(p + 0x18) = sub_1409301c0();
    *(void **)(p + 0x20) = sub_1409301c0();
}
