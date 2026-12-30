extern "C" char g_14113dad8;
extern "C" void sub_1409d9eb0(void *);
struct sub_140af5fe0 {char data[0x8];~sub_140af5fe0();};
struct sub_140af6cf0 {char data[0x20];~sub_140af6cf0();};
struct sub_14056ae80 {char data[0x18];~sub_14056ae80();};
struct sub_1409cc280 : sub_140af5fe0 {
    sub_140af6cf0 base;
    sub_14056ae80 a, b;
    ~sub_1409cc280();
};
sub_1409cc280::~sub_1409cc280() {
    *(void **)this = &g_14113dad8;
    sub_1409d9eb0(this);
}
