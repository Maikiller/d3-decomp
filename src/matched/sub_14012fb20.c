extern "C" void sub_140175be0(void *, int, const char *, int, const char *);
extern "C" const char g_140fc6ead[];
struct Str {
    union { char buf[0x10]; char *ptr; };
    unsigned __int64 size, res;
    ~Str() noexcept(false) {
        if (res > 0xf) sub_140175be0(ptr, 0, g_140fc6ead, 0, g_140fc6ead);
        size = 0;
        res = 0xf;
        buf[0] = 0;
    }
};
struct sub_140120340 { ~sub_140120340() noexcept(false); };
struct Base { virtual ~Base() noexcept(false) {} void *pad; };
struct sub_14012fb20 : Base {
    Str a, b;
    char pad[0x20];
    sub_140120340 c;
    virtual ~sub_14012fb20() noexcept(false);
};
sub_14012fb20::~sub_14012fb20() noexcept(false) {}
