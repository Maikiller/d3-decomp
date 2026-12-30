extern "C" void sub_140bfb1e0(void *, void *);
extern "C" void sub_140bfb410(void *);
extern "C" bool sub_140bfc950(void *);
struct Guard {
    void *handle;
    Guard(void *p) { sub_140bfb1e0(this, p); }
    ~Guard() { sub_140bfb410(this); }
};
bool sub_140bfc910(char *p) {
    Guard guard(p+0x80);
    return sub_140bfc950(p);
}
