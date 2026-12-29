extern char *sub_14036fb10(void);
extern void sub_14055df60(void *,void *);
void sub_140330b70(void *p) {
    char *v = *(char **)(sub_14036fb10() + 0x20);
    sub_14055df60(*(char **)(v + 0x140) + 0xa0, p);
}
