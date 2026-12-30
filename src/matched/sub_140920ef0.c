extern char *sub_1402f5130(char *, const char *);
extern int sub_1402f8c20(char *, unsigned __int64, const char *, ...);
extern const char g_140fd1dac[], g_141058bcc[], g_140fc807c[];
typedef struct { char *name; int *value; } Pair;
static __forceinline void put(char *out, char *buffer, __int64 n) {
    __int64 off = *(int *)(*(char **)out + 0x4);
    int status = *(int *)(out + off + 0x18);
    if (!status) {
        void *sink = *(void **)(out + off + 0x10);
        if (((__int64 (*)(void *, char *, __int64))(*(void ***)sink)[10])(sink, buffer, n) != n)
            *(int *)(out + *(int *)(*(char **)out + 0x4) + 0x18) |= 1;
    } else
        *(int *)(out + off + 0x18) = status | 1;
}
static __forceinline char *num(char *out, const int *v) {
    char buffer[0x18];
    __int64 n = sub_1402f8c20(buffer, 0x18, g_140fc807c, *v);
    if (n > 0) put(out, buffer, n);
    return out;
}
struct W { int *p; __forceinline operator int() const { return *p; } }; struct P2 { char *name; W value; };
static __forceinline char *num3(char *out, const W &v) { char buffer[0x18]; __int64 n = sub_1402f8c20(buffer, 0x18, g_140fc807c, (int)v); if (n > 0) put(out, buffer, n); return out; }
char *sub_140920ef0(char *s, const P2 &p) { return num3(sub_1402f5130(sub_1402f5130(sub_1402f5130(s, g_140fd1dac), p.name), g_141058bcc), p.value); }
