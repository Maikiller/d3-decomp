extern void *g_14146dd40;
extern void *sub_140175460(int);
extern void *sub_140179450(void *);
void *sub_14017b9d0(void)
{
    if (!g_14146dd40) {
        void *p = sub_140175460(0x68);
        g_14146dd40 = p ? sub_140179450(p) : 0;
    }
    return g_14146dd40;
}
