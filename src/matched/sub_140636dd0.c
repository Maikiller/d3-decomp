typedef void (*Callback)(char *, int, int);
struct sub_14020b7b0 { char storage[0x20]; ~sub_14020b7b0(); };
struct Holder { sub_14020b7b0 member; ~Holder() {} };
struct Entry { Holder holder; ~Entry() {} };
struct sub_140636dd0 { __int64 header; Entry member; ~sub_140636dd0(); };
sub_140636dd0::~sub_140636dd0() {
    Callback f = **(Callback **)((char *)this + 0x30);
    f((char *)this + 0x38, 0, 0);
}
