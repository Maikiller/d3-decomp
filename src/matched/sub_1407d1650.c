extern char *sub_140773c40(void);
extern void sub_1407d2480(void *);
void sub_1407d1650(void)
{
    char *p = sub_140773c40();
    sub_1407d2480(*(void **)(p + 0x1a0));
    sub_1407d2480(*(void **)(p + 0x198));
    *(void **)(p + 0x1a0) = 0;
    *(void **)(p + 0x198) = 0;
}
