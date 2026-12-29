struct It { unsigned short idx; char *p; };
extern "C" char *g_1416f5250;
extern "C" void *sub_1404d2880(void *, It *);
extern "C" void sub_1404d3a80(void *);
extern "C" void sub_1404d2f20(int id)
{
    char *g = g_1416f5250;
    void *m = *(void **)(g + 0xa08);
    if (m) {
        It it;
        it.idx = 0xffff;
        it.p = 0;
        while (sub_1404d2880(m, &it)) {
            if (*(int *)(it.p + 0x11c) == id && *(int *)(it.p + 0x120) != -1)
                sub_1404d3a80(it.p);
            m = *(void **)(g + 0xa08);
        }
    }
}
