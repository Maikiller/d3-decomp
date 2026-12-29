struct It { unsigned short id; char *p; };
extern "C" char *g_1416f5250;
extern "C" void *sub_1403cdda0(void *, It *);
extern "C" void sub_1403cee70(int);
extern "C" void sub_1403cd5c0(void *);
extern "C" void sub_1403cfe90()
{
    char *g = g_1416f5250;
    if (*(void **)(g + 0xa58)) {
    {
    It it;
    it.id = 0xffff;
    it.p = 0;
    while (sub_1403cdda0(*(void **)(g + 0xa58), &it))
        sub_1403cee70(*(int *)it.p);
    }
        sub_1403cd5c0(*(void **)(g + 0xa58));
    }
}
