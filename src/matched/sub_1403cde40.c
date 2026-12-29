struct It { unsigned short idx; char *p; };
extern "C" char *g_1416f5250;
extern "C" void *sub_1403cdda0(void *, It *);
extern "C" void sub_1403d4ac0(void *);
extern "C" void sub_1403cde40(int id)
{
    char *g = g_1416f5250;
    void *m = *(void **)(g + 0xa58);
    if (m) {
        It it;
        it.idx = 0xffff;
        it.p = 0;
        while (sub_1403cdda0(m, &it)) {
            if (*(int *)(it.p + 0x1c8) == id && *(int *)(it.p + 0x1cc) != -1)
                sub_1403d4ac0(it.p);
            m = *(void **)(g + 0xa58);
        }
    }
}
