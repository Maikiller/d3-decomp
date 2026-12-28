extern void *sub_14097af50(void);
extern void *sub_14097af80(void);
void sub_140974490(char *p)
{
    *(void **)(p + 0x18) = sub_14097af50();
    *(void **)(p + 0x20) = sub_14097af80();
}
