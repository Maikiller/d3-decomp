extern "C" void sub_140b77db0(void *, void *), sub_140179870(void *), sub_140ba5ce0(char *, void *, unsigned);
struct Guard {
    void *lock;
    Guard(void *p) { sub_140b77db0(this, p); }
    ~Guard() { sub_140179870(this); }
};
typedef void (*Notify)(void *, char *, unsigned);
unsigned char sub_140ba74e0(char *p, void *buffer, unsigned n) {
    if (!buffer || !n)
        return 3;
    Guard guard(p + 0x1b8);
    sub_140ba5ce0(p + 0x20, buffer, n);
    Notify notify = *(Notify *)(p + 0x8);
    if (notify)
        notify(*(void **)(p + 0x18), p, n);
    return 0;
}
