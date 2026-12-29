extern char *g_14166efa0;
void sub_140306ae0(void);
void *sub_140306450(int);

void *sub_140302910(void) {
    sub_140306ae0();
    if (g_14166efa0) return sub_140306450(*(unsigned __int64 *)(g_14166efa0 + 0x188) > 0);
    return 0;
}
