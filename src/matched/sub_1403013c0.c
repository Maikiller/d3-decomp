extern char *sub_14036fb10(void);
extern void *sub_1401ba3b0(void);
extern void sub_1402a80e0(void *);
extern void sub_1402d6840(int);
typedef int (*Check)(void *);
void sub_1403013c0(void) {
    char *obj = *(char **)(*(char **)(sub_14036fb10() + 0x20) + 0x48);
    if ((**(Check **)obj)(obj)) {
        sub_1402a80e0(sub_1401ba3b0());
        sub_1402d6840(0);
    }
}
