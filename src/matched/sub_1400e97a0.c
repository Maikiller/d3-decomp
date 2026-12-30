typedef __int64 i64;
struct sub_1401895e0 {
    char d[0xc0];
    sub_1401895e0(const char *, void *, int, i64, int);
};
typedef sub_1401895e0 Field;
inline void *operator new(unsigned __int64, void *p) { return p; }
extern "C" Field sub_1401892e0(const char *, void *, int, i64, i64, i64);
extern "C" char g_140fc6ead[];
extern "C" void *g_141405370, *g_1413e0398, *g_1413e03b8, *g_1413e0380;
struct Table {
    char a[5 * 0xc0];
    __forceinline Table() {
        Field *f = (Field *)a;
        new (&f[0]) Field(g_140fc6ead, g_1413e0398, 0, 0, 0x1);
        f[1] = sub_1401892e0(g_140fc6ead, g_1413e0398, 0x4, 0, 0xffffffffffffffff, 0x22);
        new (&f[2]) Field(g_140fc6ead, g_1413e0398, 0x8, 0, 0x1);
        new (&f[3]) Field(g_140fc6ead, g_1413e0398, 0xc, 0, 0x1);
        new (&f[4]) Field(0, g_1413e0380, 0x10, 0, 0);
    }
};
Table g_1417d0fe0x;
