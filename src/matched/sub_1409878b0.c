extern void *sub_14094d200(void);
extern void *sub_1409df9f0(void);
void sub_1409878b0(char *p)
{
    *(void **)(p + 0x18) = sub_14094d200();
    *(void **)(p + 0x20) = sub_1409df9f0();
}
