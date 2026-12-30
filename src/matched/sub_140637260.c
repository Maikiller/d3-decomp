struct sub_14017db80 { ~sub_14017db80(); };
struct sub_1401ff980 { ~sub_1401ff980(); };
struct Owned : sub_1401ff980 { char state[0x2d0]; sub_14017db80 member; };
struct Holder {
    char raw[0x2e8];
    bool set;
    __forceinline void reset() { if (set) ((Owned *)raw)->~Owned(); }
};
extern "C" void sub_140637260(Holder *h) { h->reset(); }
