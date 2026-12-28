extern void sub_1401eaac0(void *a);
extern unsigned __int64 *sub_1401ba3b0(void);
extern char *sub_1401983c0(void *a);
extern int sub_140701fe0(int n);
void sub_14050d930(char *a)
{
    sub_1401eaac0(a);
    if (*(unsigned __int64 *)(a + 0x1298) != *sub_1401ba3b0()) {
        char *o = sub_1401983c0(a + 0x1298);
        *(int *)(o + 0x9f0) = sub_140701fe0(10);
    }
}
