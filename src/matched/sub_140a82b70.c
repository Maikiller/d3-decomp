extern "C" {
extern char g_14115c4a8, g_141142768, g_140fe5c18;
void sub_140175470(void *, unsigned __int64);
}
#pragma code_seg(".aux")
struct Base {
    void *volatile table;
    __forceinline ~Base() noexcept(false) { table = &g_140fe5c18; }
};
struct Object : Base {
    __forceinline ~Object() noexcept(false) { table = &g_141142768; }
};
#pragma code_seg()
extern "C" char *sub_140a82b70(Object *p, unsigned char flags) {
    char *base = (char *)p - 0x10;
    __int64 offset = *(int *)(*(char **)base + 0x4);
    *(void **)((char *)p + offset - 0x10) = &g_14115c4a8;
    p->~Object();
    if (flags & 1)
        sub_140175470(base, 0x30);
    return base;
}
