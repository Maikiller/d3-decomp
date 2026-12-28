extern void *sub_14094ced0(void);
extern void *sub_14094cd50(void);
void sub_14093a600(char *p)
{
    *(void **)(p + 0x18) = sub_14094ced0();
    *(void **)(p + 0x20) = sub_14094cd50();
}
