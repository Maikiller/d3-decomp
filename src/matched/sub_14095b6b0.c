extern "C" void sub_140961a20(void *);
struct M8 { char d[0x20]; ~M8(); };
struct M28 { char d[0x18]; ~M28(); };
struct M40 { char d[0x18]; ~M40(); };
struct Base { virtual ~Base(); };
struct D : Base {
    M8 a; M28 b; M40 c; M40 e;
    virtual ~D();
};
D::~D() { sub_140961a20(this); }
