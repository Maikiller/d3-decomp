extern void *g_14167d978;
extern void sub_1403c9a80(int);
extern void sub_1403df410(int);

void sub_1403df2a0(void)
{
    if ((*(int *)((char *)g_14167d978 + 0x8)) != -1) {
        sub_1403c9a80((*(int *)((char *)g_14167d978 + 0x8)));
        (*(int *)((char *)g_14167d978 + 0x8)) = -1;
        sub_1403df410(0);
    }
}
