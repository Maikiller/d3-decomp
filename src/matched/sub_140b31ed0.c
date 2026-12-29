extern "C" {
    extern char g_140fcd0f0[];
}
struct Elem { char d[0x50]; };
struct Tag {};
struct Src { Elem *data; unsigned __int64 size; };
struct Vec { Elem *data; unsigned __int64 size; unsigned __int64 capacity; };
extern "C" unsigned __int64 sub_14064f430(Elem *, Elem *);
extern "C" Elem *sub_140175bf0(unsigned __int64, const char *, int);
extern "C" void sub_140b30570(Elem *, Elem *, Elem *, Tag);

extern "C" Vec *sub_140b31ed0(Vec *out, const Src *src)
{
    out->data = 0;
    out->size = 0;
    out->capacity = 0;
    Elem *first = src->data;
    Elem *last = first + src->size;
    unsigned __int64 n = sub_14064f430(first, last);
    out->data = sub_140175bf0(n * 0x50, g_140fcd0f0, 0x34);
    out->capacity = n & 0x7fffffffffffffff;
    sub_140b30570(first, last, out->data, Tag());
    out->size = n;
    return out;
}
