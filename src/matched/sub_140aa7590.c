extern "C" void sub_140175be0(void *);
struct Vec {
    void *p; char pad[0x8]; __int64 cap;
    ~Vec() { if (cap >= 0) sub_140175be0(p); }
};
struct Pair { Vec a; char pad[0x30 - 0x18]; Vec b; };
struct sub_140aa7590 { Vec v; char pad[0x28 - 0x18]; Pair pair; ~sub_140aa7590(); };
sub_140aa7590::~sub_140aa7590() {}
