extern char *g_14166f070;
char *sub_14036fb10(void);
typedef int (*Read)(void *);
void sub_140336220(void) {
    if (g_14166f070) {
        char *obj = *(char **)(sub_14036fb10() + 0x20);
        void *source = *(void **)(obj + 0x8);
        *(int *)(g_14166f070 + 0x8) = (*(Read **)source)[26](source);
    }
}
