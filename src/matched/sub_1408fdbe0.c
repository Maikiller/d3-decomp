extern "C" void *sub_140175460(unsigned __int64);
extern "C" char *sub_1406030c0(void *);
extern "C" void *sub_140607670(void *);
extern "C" void sub_14017b950(void *, const char *, __int64);
struct sub_140930890 {
    char d[0x60];
    sub_140930890();
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};

struct View { const char *p; __int64 n; };
struct Str {
    __forceinline Str &operator=(const View &v)
    {
        if ((void *)this != (void *)&v)
            sub_14017b950(this, v.p, v.n);
        return *this;
    }
};
struct Msg {
    char d[0x10];
    int has;
    char d1[0xc];
    sub_140930890 *x;
    __forceinline void set_name(const View &v)
    {
        *(Str *)sub_140607670(this) = v;
        has |= 0x2;
    }
    __forceinline sub_140930890 *mutable_x()
    {
        if (!x)
            x = new sub_140930890;
        return x;
    }
};
void sub_1408fdbe0(void *a, const View &v)
{
    Msg *m = (Msg *)sub_1406030c0(a);
    m->set_name(v);
    m->mutable_x();
}
