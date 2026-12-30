extern char g_14159a640[];
extern int sub_14019cd20(char *);
extern char *sub_1401983c0(char *);
extern void *sub_1401ba3b0(void);
extern void sub_1402a80e0(void *);
void sub_140302740(void) {
    if (sub_14019cd20(g_14159a640) && !(sub_1401983c0(g_14159a640)[0x18] & 4))
        sub_1402a80e0(sub_1401ba3b0());
}
