extern "C" {
extern char g_141161fa0;
void sub_140ace910(void *);
void sub_140175be0(void *);
void sub_140ad1da0(void *);
}
struct Base { void *vt; __forceinline ~Base() noexcept(false) { sub_140ad1da0(this); } };
struct Arr {
    void *data;
    __int64 size, cap;
    __forceinline ~Arr() { if (cap >= 0) sub_140175be0(data); }
};
struct sub_140accd90 : Base { Arr a; ~sub_140accd90() noexcept(false); };
sub_140accd90::~sub_140accd90() noexcept(false)
{
    vt = &g_141161fa0;
    sub_140ace910(this);
}
