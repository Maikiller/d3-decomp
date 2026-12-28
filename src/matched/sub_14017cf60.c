extern void sub_14017d270(void *);
char *sub_14017cf60(char *p)
{
    *(void **)(p + 0x9940) = 0;
    *(void **)(p + 0x9948) = 0;
    *(void **)(p + 0x9950) = 0;
    sub_14017d270(p);
    return p;
}
