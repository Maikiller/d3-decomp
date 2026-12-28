extern __int64 volatile g_14181dcc0;
__int64 _InterlockedExchange64(__int64 volatile *, __int64);
int sub_140c71ec8(void);
int sub_140c710e8(char keep) {
    int e = sub_140c71ec8();
    if (e && !keep) _InterlockedExchange64(&g_14181dcc0, 0);
    return e;
}
