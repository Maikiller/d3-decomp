extern void sub_140306ae0(void);
extern void sub_1403067b0(void);
extern void sub_140306450(int);
extern char *g_14166efa0;

void sub_1403028d0(void) {
    sub_140306ae0();
    sub_1403067b0();
    if (g_14166efa0)
        sub_140306450(*(unsigned __int64 *)(g_14166efa0 + 0x188) > 0);
}
