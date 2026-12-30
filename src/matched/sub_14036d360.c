extern char g_141623080[];
extern char *sub_1401983c0(char *);
extern void *sub_1401c4cc0(void);
extern void sub_14036c5b0(void *, int, int, int);
extern void sub_14036c000(void);
void sub_14036d360(void) {
    if (!(sub_1401983c0(g_141623080)[0x18] & 4))
        sub_14036c5b0(sub_1401c4cc0(), -1, -1, 0);
    else
        sub_14036c000();
}
