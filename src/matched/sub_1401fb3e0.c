extern int sub_14019f6b0(void *);
extern int sub_1401f2610(void *, int);
extern void sub_1401fb570(void *, int, int);

void sub_1401fb3e0(char *p)
{
    int key = sub_14019f6b0(p + 0xa60);
    sub_1401fb570(p, 0, sub_1401f2610(p + 0xa60, key));
}
