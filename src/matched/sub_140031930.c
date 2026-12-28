typedef __int64 i64;
struct sub_1401895e0 {
    char d[0xc0];
    sub_1401895e0(const char *, void *, int, i64, int);
};
typedef sub_1401895e0 Field;
inline void *operator new(unsigned __int64, void *p) { return p; }
extern "C" Field sub_140189770(const char *, void *, int, int, int);
extern "C" char g_140fc6ead[];
extern "C" void *g_1413e0398, *g_1413e02c0, *g_1413e2278, *g_1413e0380;
struct Table {
    char a[4 * 0xc0];
    __forceinline Table() {
        Field *f = (Field *)a;
        new (&f[0]) Field(g_140fc6ead, g_1413e0398, 0, 0, 0x1);
        new (&f[1]) Field(g_140fc6ead, g_1413e02c0, 0x4, 0, 0);
        f[2] = sub_140189770(g_140fc6ead, g_1413e2278, 0x10, 0x21, -12);
        new (&f[3]) Field(0, g_1413e0380, 0x18, 0, 0);
    }
};
Table g_14147bd20x;
