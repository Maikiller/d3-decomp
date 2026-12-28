__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long g_141707b10;
struct strm {
    const void *next_in; unsigned avail_in; unsigned total_in;
    void *next_out; unsigned avail_out; unsigned total_out;
    const char *msg; char pad[0x58 - 0x28];
};
extern void *sub_1401757a0(int size, int a, int b, int c);
extern int sub_140c297c0(strm *s, const char *version, int size);
extern int sub_140c297d0(strm *s);
extern int sub_140c27e60(strm *s, int flush);
extern int sub_140170f40(int cat, int lvl, int c);
extern void sub_140170df0(int cat, int lvl, int c, const char *fmt, ...);
int sub_1408a6940(int flush, int reset, const void *src, int n, void *dst, int dstsize)
{
    char *t = (char *)TlsGetValue(g_141707b10);
    strm *s = *(strm **)(t + 0x80);
    int r, produced;
    if (!s) {
        s = (strm *)sub_1401757a0(0x58, 4, 0, 1);
        *(strm **)(t + 0x80) = s;
        if (sub_140c297c0(s, "1.2.11", 0x58))
            return 0;
    } else if (reset) {
        sub_140c297d0(s);
    }
    s = *(strm **)(t + 0x80);
    s->next_in = src;
    s->avail_out = dstsize;
    s->avail_in = n;
    s->next_out = dst;
    r = sub_140c27e60(s, flush);
    if (r) {
        if (sub_140170f40(5, 3, 0))
            sub_140170df0(5, 3, 0, "Error %d %d %d %s", n, dstsize, r, s->msg ? s->msg : "");
        return 0;
    }
    produced = dstsize - s->avail_out;
    if (s->avail_in) {
        if (sub_140170f40(5, 3, 0))
            sub_140170df0(5, 3, 0, "Leftover %d %d %d %d", n, dstsize, produced, s->avail_in);
        return 0;
    }
    return produced;
}
