extern void *sub_14094cd80(void);
extern void *sub_14094cff0(void);
void sub_14093a6f0(char *p)
{
    *(void **)(p + 0x18) = sub_14094cd80();
    *(void **)(p + 0x20) = sub_14094cff0();
}
