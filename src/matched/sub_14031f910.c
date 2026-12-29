extern "C" { extern void *g_14166f010; extern char g_141561cd0[]; void *sub_140197f00(void *); void *sub_1405003a0(void *); }
extern "C" unsigned sub_14031f910()
{
    if (g_14166f010) {
        char *a = (char *)sub_140197f00(g_141561cd0);
        if (*(int *)(a + 0xab8) != -1) {
            void *(*fn)(void *, int) = *(void *(**)(void *, int))(*(char **)a + 0x148);
            char *b = (char *)sub_1405003a0(fn(a, *(int *)(a + 0xab8)));
            if (b)
                return *(unsigned *)(b + 0xc80);
        }
    }
    return 0xffffffff;
}
