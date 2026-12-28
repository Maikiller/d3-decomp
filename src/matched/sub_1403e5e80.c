extern char g_141621190;
extern int sub_14019cd20(void *);
extern void *sub_1401983c0(void *);
extern void sub_1403e6300(void);

void sub_1403e5e80(void) {
    if (sub_14019cd20(&g_141621190) && (*(unsigned char *)((char *)sub_1401983c0(&g_141621190) + 0x18) & 0x4))
        sub_1403e6300();
}
