extern void *sub_14097ae60(void);
extern void *sub_14097ae00(void);
void sub_140974440(char *p)
{
    *(void **)(p + 0x18) = sub_14097ae60();
    *(void **)(p + 0x20) = sub_14097ae00();
}
