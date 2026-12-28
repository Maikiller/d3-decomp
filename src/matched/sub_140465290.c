extern char g_1415c5f60;
extern int sub_14019cd20(void *);
extern char *sub_1401983c0(void *);
extern void **sub_14036fb10(void);
extern void sub_1403750d0(void *, void *);
void sub_140465290(void) {
    if (sub_14019cd20(&g_1415c5f60) && !(sub_1401983c0(&g_1415c5f60)[0x18] & 0x4))
        sub_1403750d0(*sub_14036fb10(), &g_1415c5f60);
}
