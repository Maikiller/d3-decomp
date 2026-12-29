struct Interface {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6();
    virtual int run();
};
struct First { char a[0x8]; };
struct Second { char b[0x8]; };
struct Owner : First, Second { char pad[0x350]; Interface *impl; };
extern "C" int sub_140d23950(Second *p) {
    return static_cast<Owner *>(p)->impl->run() ? 0x31 : 0;
}
