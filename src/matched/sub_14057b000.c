typedef unsigned __int64 U;
void *operator new(U) noexcept;
extern "C" U strlen(const char *);
#pragma intrinsic(strlen)
struct String {
    char *ptr;
    U length, capacity;
    char local[0x10];
    String() {
        length = 0;
        ptr = local;
        capacity = (capacity & 0x800000000000000fULL) | 0xf;
        capacity |= 0x8000000000000000ULL;
        *ptr = 0;
    }
};
extern String *g_14180aec8;
void sub_14017b950(String *, const char *, U);
extern "C" void sub_14057b000(char *p, const char *s)
{
    *(int *)(p + 0x30) |= 64;
    String *&str = *(String **)(p + 0x60);
    if (str == g_14180aec8)
        str = new String;
    sub_14017b950(str, s, *s ? strlen(s) : 0);
}
