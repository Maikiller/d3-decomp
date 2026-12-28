extern int sub_1402a7a70(void *, void *, void *);
extern void sub_14017dba0(void *, void *);
extern void sub_1402a7260(void *);

void sub_1402a6bc0(char *obj, void *arg, char *source)
{
    if (!sub_1402a7a70(obj, arg, source)) {
        sub_14017dba0(obj + 8, source + 0xc0);
        *(int *)(obj + 0x98) = 2;
        sub_1402a7260(obj);
    }
}
