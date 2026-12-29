extern char g_1415a4300[];
extern int sub_14019cd20(void *);
extern char *sub_1401983c0(void *);
extern int g_14105f0b8;
int sub_14047e780(void) {
    if (sub_14019cd20(g_1415a4300) && (sub_1401983c0(g_1415a4300)[0x18] & 4))
        return g_14105f0b8;
    return 0;
}
