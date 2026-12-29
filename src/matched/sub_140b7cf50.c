extern "C" void sub_140b7d260(void *);
extern "C" void sub_140113190(void *);
struct sub_140b7cf20 { ~sub_140b7cf20(); };
struct Tail : sub_140b7cf20 { ~Tail() {} };
struct sub_140b7cf50 {
    char head[0x18];
    Tail tail;
    ~sub_140b7cf50();
};
sub_140b7cf50::~sub_140b7cf50() {
    sub_140b7d260(this);
    sub_140113190((char *)this + 8);
}
