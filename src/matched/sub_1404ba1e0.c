extern "C" int sub_140170f40(int, int, int);
extern "C" char g_140fe5d94[], g_141059f08[];
struct LogStream;
extern "C" LogStream &sub_140742e90(LogStream &, const char *);
extern "C" void sub_1407432a0(LogStream *);
__forceinline LogStream &operator<<(LogStream &s, const char *t) { return sub_140742e90(s, t); }
struct sub_14017db80 { char d[0x20]; ~sub_14017db80(); };
extern "C" LogStream &sub_140743240(LogStream &, const sub_14017db80 &);
extern "C" LogStream &sub_14051f7a0(LogStream &, int);
__forceinline LogStream &operator<<(LogStream &s, const sub_14017db80 &t) { return sub_140743240(s, t); }
__forceinline LogStream &operator<<(LogStream &s, int v) { return sub_14051f7a0(s, v); }
struct Game { sub_14017db80 sub_1404a01e0(); };
extern "C" char *sub_14036fb10();
struct sub_1401bbf00 { char d[0x10]; ~sub_1401bbf00(); };
struct IosBase { virtual ~IosBase() {} };
struct Ios : IosBase { virtual ~Ios() {} char d[0x10]; };
struct LogStream : virtual Ios { char head[0x68]; sub_1401bbf00 buf; LogStream(int, int, int); };
void sub_1404ba1e0(int code) {
    if (sub_140170f40(2, 3, 0)) {
        LogStream log(2, 3, 0);
        log << g_140fe5d94 << (*(Game **)(sub_14036fb10() + 0x20))->sub_1404a01e0() << g_141059f08 << code;
        sub_1407432a0(&log);
    }
}
