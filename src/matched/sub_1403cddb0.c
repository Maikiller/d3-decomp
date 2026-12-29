struct It { unsigned short idx; char *p; };
extern "C" char *g_1416f5250;
extern "C" unsigned sub_1406ee4e0();
extern "C" void *sub_1403cdda0(void *, It *);
extern "C" void sub_1403d4ac0(void *);
extern "C" void sub_1403cddb0()
{
    unsigned t = sub_1406ee4e0();
    char *g = g_1416f5250;
    It it;
    it.p = 0;
    it.idx = 0xffff;
    while (sub_1403cdda0(*(void **)(g + 0xa58), &it)) {
        if (*(int *)(it.p + 0x1cc) != -1 && *(int *)(it.p + 0x1c8) != -1 && *(unsigned *)(it.p + 0x1c4) < t)
            sub_1403d4ac0(it.p);
    }
}
