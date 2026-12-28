extern void *sub_14094d050(void);
extern void *sub_14094cfc0(void);
void sub_14093a670(char *p)
{
    *(void **)(p + 0x18) = sub_14094d050();
    *(void **)(p + 0x20) = sub_14094cfc0();
}
