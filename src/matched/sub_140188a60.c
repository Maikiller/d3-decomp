struct D { char pad[0x20]; float lo; char p1[4]; float hi; char p2[4]; unsigned int flags; char p3[0x18]; short bits; };
struct W { char pad[0x10]; __int64 cap; __int64 pos; };
struct H { unsigned short v; };
extern "C" void sub_140189b70(H *, float);
extern "C" void sub_14018a0c0(W *, unsigned int);
extern "C" void sub_140171830(int, const char *, int, int);
extern "C" __declspec(noreturn) void sub_140176250(int);
extern "C" char g_140fc6ead[];
extern "C" int sub_140188a60(float *in, D *d, W *w)
{
    if (d->bits + w->pos > (unsigned __int64)w->cap)
        return 0;
    unsigned int fl = d->flags;
    float v = *in;
    if (!(fl & 0x10) || (v >= d->lo && !(v > d->hi))) {
        if (fl & 0x80) {
            H h;
            sub_140189b70(&h, v);
            sub_14018a0c0(w, h.v);
        } else {
            sub_14018a0c0(w, *(unsigned int *)&v);
        }
        return 1;
    }
    sub_140171830(0, g_140fc6ead, 0x36a, 1);
    sub_140176250(1);
}
