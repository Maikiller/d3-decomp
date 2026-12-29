struct Result { ~Result(); };
struct Source { virtual void f0() = 0; virtual void f1() = 0; virtual void f2() = 0; virtual Result fetch() = 0; };
struct Owner {
    Result sub_140a77b40();
};
Result Owner::sub_140a77b40() {
    return (*(Source **)((char *)this + 0x58))->fetch();
}
