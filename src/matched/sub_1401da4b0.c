extern void sub_1401da470(void *);
extern void sub_1401dfdf0(void *, int);

void sub_1401da4b0(char *p)
{
    sub_1401da470(p);
    sub_1401dfdf0(p, 0);
    *(int *)(p + 0x44) = 0;
}
