struct Buffer { void *vt; char *begin, *cur; unsigned __int64 size; };
struct Fmt { char d[0x20]; };
struct Alloc {};
extern "C" {
void sub_140c1a800(Fmt *, int, int);
void sub_140c19880(Fmt *, __int64, Buffer *);
void sub_140c1ab80(Buffer *);
extern void *g_141141590[];
}
struct sub_140a9d150 {
    char d[0x20];
    sub_140a9d150(const char *, const Alloc &);
    ~sub_140a9d150();
};
extern "C" sub_140a9d150 sub_140b769a0(int n) {
    char text[0x40];
    Buffer buf = { g_141141590, text, text, 0x20 };
    Fmt fmt;
    sub_140c1a800(&fmt, 0x64, 4);
    sub_140c19880(&fmt, n, &buf);
    sub_140c1ab80(&buf);
    return sub_140a9d150(text, Alloc());
}
