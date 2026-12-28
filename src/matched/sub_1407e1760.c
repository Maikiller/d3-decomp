extern "C" void *g_1417a0180;
extern "C" void sub_1406ff870(void *, void **);
struct Ref {
    int owned;
    void *ptr;
    __forceinline Ref(void *p) : owned(0), ptr(p) {}
    __forceinline Ref(const Ref &o) : owned(0), ptr(o.ptr) {}
    __forceinline ~Ref() {
        if (owned && ptr) {
            void *tmp = ptr;
            sub_1406ff870(g_1417a0180, &tmp);
        }
    }
};
extern "C" int sub_1407deee0(Ref, int);
extern "C" int sub_1407e1760(Ref h) {
    return sub_1407deee0(h, 0x500d0);
}
