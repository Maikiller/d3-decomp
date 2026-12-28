void sub_140d72490(void *, void *, int);
int sub_140d84b00(char *p, unsigned i, void *q, int count)
{
    sub_140d72490(q, (*(void ***)(p + 0x240))[i], count);
    return 0;
}
