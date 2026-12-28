extern void *sub_1409301f0(void);
extern void *sub_1409301c0(void);
void sub_140964510(char *p)
{
    *(void **)(p + 0x18) = sub_1409301f0();
    *(void **)(p + 0x20) = sub_1409301c0();
}
