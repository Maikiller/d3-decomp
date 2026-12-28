extern "C" {
extern char g_141142778, g_141142768, g_140fe5c18;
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
extern "C" char *sub_1409f6da0(Object *p, unsigned char flags) {
    char *base = (char *)p - 0x8;
    __int64 offset = *(int *)(*(char **)base + 0x4);
    *(void **)((char *)p + offset - 0x8) = &g_141142778;
    p->~Object();
    if (flags & 1)
        sub_140175470(base, 0x28);
    return base;
}
