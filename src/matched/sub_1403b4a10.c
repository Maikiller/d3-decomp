struct It { unsigned short id; char *p; };
extern "C" char *g_1416f5250;
extern "C" void *sub_1401cb200(void *, It *);
extern "C" void sub_1403ac9b0(int);
extern "C" void sub_1403aa5f0(void *);
extern "C" void sub_1403b4a10()
{
    char *g = g_1416f5250;
    if (*(void **)(g + 0xa20)) {
    {
    It it;
    it.id = 0xffff;
    it.p = 0;
    while (sub_1401cb200(*(void **)(g + 0xa20), &it))
        sub_1403ac9b0(*(int *)it.p);
    }
        sub_1403aa5f0(*(void **)(g + 0xa20));
    }
}
