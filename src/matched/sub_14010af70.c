typedef __int64 i64;
struct sub_1401895e0 {
    char d[0xc0];
    sub_1401895e0(const char *, void *, int, i64, int);
};
typedef sub_1401895e0 Field;
inline void *operator new(unsigned __int64, void *p) { return p; }
extern "C" Field sub_140189430(const char *, void *, int, i64, int, int, int);
extern "C" char g_140fc6ead[];
extern "C" void *g_1414266c0, *g_1413e0398, *g_1413e0380;
struct Table {
    char a[3 * 0xc0];
    __forceinline Table() {
        Field *f = (Field *)a;
        new (&f[0]) Field(g_140fc6ead, g_1414266c0, 0, 0, 0x1);
        f[1] = sub_140189430(g_140fc6ead, g_1413e0398, 0x10, 0, 0x1, 0x8, 0);
        new (&f[2]) Field(0, g_1413e0380, 0x30, 0, 0);
    }
};
Table g_1418627b0;
