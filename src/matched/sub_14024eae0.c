struct It { unsigned short id; char *p; };
extern "C" char *g_1416f5250;
extern "C" void *sub_14024f9c0(void *, It *);
extern "C" void sub_14024fd30(int);
extern "C" void sub_14024eae0()
{
    char *g = g_1416f5250;
    It it;
    it.id = 0xffff;
    it.p = 0;
    while (sub_14024f9c0(*(void **)(g + 0xa10), &it))
        sub_14024fd30(*(int *)(it.p + 0x38));
}
