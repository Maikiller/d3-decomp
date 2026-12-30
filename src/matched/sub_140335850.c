extern char *sub_14036fb10(void);
extern char *g_14166f070;
typedef int (*Method)(char *);
void sub_140335850(void) {
    char *obj = *(char **)(*(char **)(sub_14036fb10() + 0x20) + 0x8);
    int value = (*(Method *)(*(char **)obj + 0xd8))(obj);
    char *p = g_14166f070;
    if (p && *(int *)(p + 0xc) != value) {
        *(int *)(p + 0xc) = value;
        *(int *)(p + 0x10) = value != 0;
    }
}
