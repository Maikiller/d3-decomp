extern "C" {
extern char g_1411584e8;
void sub_140a4e090(void *);
void sub_140175be0(void *);
void sub_140ad1da0(void *);
}
struct Base { void *vt; __forceinline ~Base() noexcept(false) { sub_140ad1da0(this); } };
struct Arr {
    void *data;
    __int64 size, cap;
    __forceinline ~Arr() { if (cap >= 0) sub_140175be0(data); }
};
struct sub_140a4cfc0 : Base { Arr a; ~sub_140a4cfc0() noexcept(false); };
sub_140a4cfc0::~sub_140a4cfc0() noexcept(false)
{
    vt = &g_1411584e8;
    sub_140a4e090(this);
}
