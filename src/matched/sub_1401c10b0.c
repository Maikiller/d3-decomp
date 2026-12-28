char *sub_14036fb10(void);
typedef void (*Method)(void *);
void sub_1401c10b0(void)
{
    char *p = *(char **)(sub_14036fb10() + 32);
    void *obj = *(void **)(p + 40);
    (*(Method **)obj)[20](obj);
}
