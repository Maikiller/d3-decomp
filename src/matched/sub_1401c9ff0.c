extern int *sub_1401c9b10(void);
extern int sub_1401c9df0(void);
extern void sub_1401ceae0(void *);

void sub_1401c9ff0(char *p)
{
    int *flags = sub_1401c9b10();
    if (flags && (*flags & 64)) return;
    if (flags) *flags |= 64;
    if (!sub_1401c9df0()) sub_1401ceae0(p);
}
