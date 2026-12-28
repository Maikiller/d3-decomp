extern void sub_1401cf970(void *);

char *sub_1401cf9b0(char *p)
{
    *(int *)p = -1;
    sub_1401cf970(p + 0x28);
    return p;
}
