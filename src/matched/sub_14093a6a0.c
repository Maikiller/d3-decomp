extern void *sub_14094d110(void);
extern void *sub_14094d260(void);
void sub_14093a6a0(char *p)
{
    *(void **)(p + 0x18) = sub_14094d110();
    *(void **)(p + 0x30) = sub_14094d260();
}
