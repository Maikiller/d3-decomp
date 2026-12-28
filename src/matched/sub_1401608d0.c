__declspec(dllimport) __declspec(noreturn) void invalid(void);
extern void sub_140175470(void *, unsigned __int64);
void f(void *a, char *ptr, unsigned __int64 n) {
    unsigned __int64 bytes = n * 132;
    if (bytes >= 4096) {
        char *base = ((char **)ptr)[-1];
        bytes += 39;
        if ((unsigned __int64)(ptr - base - 8) > 31) invalid();
        ptr = base;
    }
    sub_140175470(ptr, bytes);
}
