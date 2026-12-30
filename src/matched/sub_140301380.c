extern char *sub_14036fb10(void);
extern void *sub_1401ba3b0(void);
extern void sub_1402a80e0(void *);
extern void sub_1402d6840(int);
typedef int (*Check)(void *);
void sub_140301380(void) {
    char *v = *(char **)(sub_14036fb10() + 0x20);
    Check **obj = *(Check ***)(v + 0x48);
    if ((**obj)(obj)) {
        sub_1402a80e0(sub_1401ba3b0());
        sub_1402d6840(1);
    }
}
