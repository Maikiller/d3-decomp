extern void sub_1402eca80(char *);
extern void **sub_14036fb10(void);
extern int sub_140372ce0(void *);
extern char *g_14166ef80;
void sub_1402ed9d0(char *p) {
    if (*(char **)(p + 8)) {
        sub_1402eca80(p);
        if (sub_140372ce0(*sub_14036fb10()) != -1)
            *(int *)(g_14166ef80 + 0x344) = 1;
    }
}
