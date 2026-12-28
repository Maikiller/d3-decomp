extern "C" {
extern char g_141158b68;
void sub_140a58cb0(void *);
void sub_140175be0(void *);
void sub_140ad1da0(void *);
}
struct Base { void *vt; __forceinline ~Base() noexcept(false) { sub_140ad1da0(this); } };
struct Arr {
    void *data;
    __int64 size, cap;
    __forceinline ~Arr() { if (cap >= 0) sub_140175be0(data); }
};
struct sub_140a51920 : Base { Arr a; ~sub_140a51920() noexcept(false); };
sub_140a51920::~sub_140a51920() noexcept(false)
{
    vt = &g_141158b68;
    sub_140a58cb0(this);
}
