extern void *sub_140197c40(void);
extern int sub_1401e64d0(void *);
extern char *g_14167d980;
extern void sub_1403df840(void);
void sub_1403dfc50(void)
{
    int i = sub_1401e64d0(sub_140197c40());
    *(int *)(g_14167d980 + 0x808) = ((int *)(g_14167d980 + 8))[i];
    sub_1403df840();
}
