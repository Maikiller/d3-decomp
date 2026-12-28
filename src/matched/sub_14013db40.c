typedef unsigned __int64 Size;
__declspec(dllimport) __declspec(noreturn) void sub_140fc2410(void);
extern void sub_140175470(void *, Size);
void sub_14013db40(void *unused, void *p, Size n) {
    Size bytes = n << 0x4;
    if (bytes >= 0x1000) {
        void *base = ((void **)p)[-1];
        Size distance = (Size)p - (Size)base;
        bytes += 0x27;
        if (distance < 0x8 || distance > 0x27) sub_140fc2410();
        p = base;
    }
    sub_140175470(p, bytes);
}
