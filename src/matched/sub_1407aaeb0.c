extern "C" void sub_1402ae450(void *);
struct sub_140ad10f0 {
    char buffer[64];
    sub_140ad10f0(int,const char *,int);
    ~sub_140ad10f0() noexcept(false) { sub_1402ae450(this); }
};
typedef sub_140ad10f0 Log;
extern "C" Log &sub_140ad1360(Log &,const char *);
struct Finish {};
extern "C" void sub_140ad1230(Finish &&,Log &);
extern "C" void sub_1407831d0(void *,void *), sub_140af7270(void *,void *);
extern "C" char g_1410b49a0[];
extern "C" void sub_1407aaeb0(char *p,char *src) {
    src == p ? sub_140ad1230(Finish(),sub_140ad1360(Log(3,g_1410b49a0,0x1a4c),"CHECK failed: (&from) != (this): ")) : (void)0;
    sub_1407831d0(p + 0x18,src + 0x18);
    unsigned bits = *(int *)(src + 0x10);
    if ((unsigned char)bits && (bits & 1)) {
        int value = *(int *)(src + 0x30);
        *(int *)(p + 0x10) |= 1;
        *(int *)(p + 0x30) = value;
    }
    sub_140af7270(p + 0x8,src + 0x8);
}
