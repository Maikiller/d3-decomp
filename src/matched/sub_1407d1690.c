extern char *sub_140778500(void);
extern void sub_1407d2480(void *);
void sub_1407d1690(void)
{
    char *p = sub_140778500();
    sub_1407d2480(*(void **)(p + 0x58));
    sub_1407d2480(*(void **)(p + 0x50));
    *(void **)(p + 0x58) = 0;
    *(void **)(p + 0x50) = 0;
}
