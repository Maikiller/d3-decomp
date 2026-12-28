extern void *sub_1409301f0(void);
extern void *sub_140961ca0(void);
void sub_140964540(char *p)
{
    *(void **)(p + 0x18) = sub_1409301f0();
    *(void **)(p + 0x20) = sub_140961ca0();
}
