extern void *sub_1409df960(void);
extern void *sub_1409df990(void);
void sub_1409dce40(char *p)
{
    *(void **)(p + 0x18) = sub_1409df960();
    *(void **)(p + 0x30) = sub_1409df990();
}
