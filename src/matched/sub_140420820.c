extern char g_141602ce0;
extern void *sub_140197f80(void *);
extern void sub_140514d10(void *, unsigned, int);
void sub_140420820(unsigned i) {
    if (i <= 3)
        {
        void *p = sub_140197f80(&g_141602ce0);
        sub_140514d10(p, i, 1);
    }
}
