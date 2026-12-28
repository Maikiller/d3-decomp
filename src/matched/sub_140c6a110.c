struct Tbl { char pad[0x80]; void (*freeBuf)(void *); int (*query)(const wchar_t *, void **); };
extern "C" Tbl *g_14181dc30;
extern "C" bool sub_140c6a110(void) {
    void *info;
    int status = g_14181dc30->query(L"NTLM", &info);
    if (status == 0)
        g_14181dc30->freeBuf(info);
    return status == 0;
}
