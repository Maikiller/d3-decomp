extern void *sub_1408b80c0(void);
extern void *sub_14089a670(void);
void sub_14088e5b0(char *p)
{
    *(void **)(p + 0x18) = sub_1408b80c0();
    *(void **)(p + 0x28) = sub_14089a670();
}
