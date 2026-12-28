extern char g_14154e350;
extern int sub_14019cd20(void *);
extern void *sub_1401983c0(void *);
extern void sub_140332fe0(void);

void sub_14032ff80(void) {
    if (sub_14019cd20(&g_14154e350) && (*(unsigned char *)((char *)sub_1401983c0(&g_14154e350) + 0x18) & 0x4))
        sub_140332fe0();
}
