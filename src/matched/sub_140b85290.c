extern "C" void sub_140b85cf0(void *);
struct sub_140b9f650 { char data[0x348]; ~sub_140b9f650() noexcept(false); };
struct sub_140b78050 { char data[0x10]; ~sub_140b78050() noexcept(false); };
struct sub_140c15950 { ~sub_140c15950() noexcept(false); };
struct Container {
    char header[0x18];
    sub_140b9f650 a;
    sub_140b78050 b;
    sub_140c15950 c;
    ~Container() noexcept(false) { sub_140b85cf0(this); }
};
void sub_140b85290(Container *p) { p->~Container(); }
