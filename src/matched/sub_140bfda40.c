extern "C" void sub_140b77db0(void *, void *);
extern "C" void sub_140c0ee30(void *);
extern "C" void sub_140179870(void *);
#pragma code_seg(".aux")
struct Guard {
    void *ptr;
    __forceinline Guard(void *src) { sub_140b77db0(this, src); }
    __forceinline ~Guard() { sub_140179870(this); }
};
#pragma code_seg()
extern "C" void sub_140bfda40(char *p) {
    Guard guard(p + 0x78);
    sub_140c0ee30(p);
}
