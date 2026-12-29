extern "C" void sub_140119b70(void *, void *, void *);
extern "C" void sub_140175470(void *, int);
struct Impl {
    void *data;
    ~Impl() noexcept(false) { sub_140119b70(this, this, ((void **)data)[1]); sub_140175470(data, 0x48); }
};
struct Mid { Impl inner; };
struct sub_14012ee90 {
    Mid impl;
    ~sub_14012ee90() noexcept(false);
};
sub_14012ee90::~sub_14012ee90() noexcept(false) {}
