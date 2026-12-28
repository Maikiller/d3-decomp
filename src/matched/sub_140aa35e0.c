extern "C" {
extern char g_14115eb18;
void sub_140aa47b0(void *);
void sub_140175be0(void *);
void sub_140ad1da0(void *);
}
struct Base { void *vt; __forceinline ~Base() noexcept(false) { sub_140ad1da0(this); } };
struct Arr {
    void *data;
    __int64 size, cap;
    __forceinline ~Arr() { if (cap >= 0) sub_140175be0(data); }
};
struct sub_140aa35e0 : Base { Arr a; ~sub_140aa35e0() noexcept(false); };
sub_140aa35e0::~sub_140aa35e0() noexcept(false)
{
    vt = &g_14115eb18;
    sub_140aa47b0(this);
}
