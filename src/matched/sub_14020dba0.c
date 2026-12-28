extern int sub_14019cd20(void *);
extern char *sub_140197c90(void *);
extern void sub_1402156c0(int, int, int);
extern void sub_1401959b0(void);

void sub_14020dba0(void *p)
{
    if (!sub_14019cd20(p)) return;
    if (*(unsigned *)(sub_140197c90(p) + 0xa70) <= 2) sub_1402156c0(1, 0, -2);
    else sub_1401959b0();
}
