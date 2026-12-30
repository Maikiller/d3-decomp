extern "C" int sub_140170f40(int, int, int);
extern "C" int sub_140524330(void *);
extern "C" char g_14105fa00[];
struct LogStream;
extern "C" LogStream &sub_140742e90(LogStream &, const char *);
extern "C" LogStream &sub_140742dd0(LogStream &, int);
extern "C" void sub_1407432a0(LogStream *);
__forceinline LogStream &operator<<(LogStream &s, const char *t) { return sub_140742e90(s, t); }
__forceinline LogStream &operator<<(LogStream &s, int v) { return sub_140742dd0(s, v); }
struct sub_1401bbf00 { char d[0x10]; ~sub_1401bbf00(); };
struct IosBase { virtual ~IosBase() {} };
struct Ios : IosBase { virtual ~Ios() {} char d[0x10]; };
struct LogStream : virtual Ios { char head[0x68]; sub_1401bbf00 buf; LogStream(int, int, int); };
void sub_140525400(char *self, int version) {
    if (sub_140170f40(2, 3, 0)) {
        LogStream log(2, 3, 0);
        log << g_14105fa00 << version;
        sub_1407432a0(&log);
    }
    *(int *)(self + 0x15c) = sub_140524330(self) != version;
    *(unsigned *)(self + 0x50) |= 0x100000;
    *(int *)(self + 0x10c) = version;
}
