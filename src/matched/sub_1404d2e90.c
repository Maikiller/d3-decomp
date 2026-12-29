struct It { unsigned short idx; char *p; };
extern "C" char *g_1416f5250;
extern "C" unsigned sub_1406ee4e0();
extern "C" void *sub_1404d2880(void *, It *);
extern "C" void sub_1404d3a80(void *);
extern "C" void sub_1404d2e90()
{
    unsigned t = sub_1406ee4e0();
    char *g = g_1416f5250;
    It it;
    it.p = 0;
    it.idx = 0xffff;
    while (sub_1404d2880(*(void **)(g + 0xa08), &it)) {
        if (*(int *)(it.p + 0x120) != -1 && *(int *)(it.p + 0x11c) != -1 && *(unsigned *)(it.p + 0x118) < t)
            sub_1404d3a80(it.p);
    }
}
