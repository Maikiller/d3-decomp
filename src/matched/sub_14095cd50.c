extern void *sub_1409301c0(void);
extern void *sub_140961c70(void);
void sub_14095cd50(char *p)
{
    *(void **)(p + 0x18) = sub_1409301c0();
    *(void **)(p + 0x20) = sub_140961c70();
}
