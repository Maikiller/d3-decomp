extern "C" void sub_140175be0(char *);
struct sub_14020b7b0 { char storage[0x20]; ~sub_14020b7b0() noexcept(false); };
struct Holder { sub_14020b7b0 member; ~Holder() noexcept(false) {} };
struct Entry { Holder holder; ~Entry() noexcept(false) {} };
struct Buffer { char *data; __int64 size, capacity, f[2]; ~Buffer() noexcept(false) { if (capacity >= 0) sub_140175be0(data); } };
struct sub_14047a3a0 : Buffer { Entry e; ~sub_14047a3a0(); };
sub_14047a3a0::~sub_14047a3a0() {}
