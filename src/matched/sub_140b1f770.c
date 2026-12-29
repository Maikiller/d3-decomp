extern "C" void sub_140175470(void *, unsigned __int64);
struct sub_1401ff7f0 { char c[0x20]; ~sub_1401ff7f0(); };
struct Owned { sub_1401ff7f0 m; ~Owned() {} };
struct W {
    Owned owned;
    void operator delete(void *p, size_t n) { sub_140175470(p,n); }
};
extern "C" void sub_140b1f770(W **p)
{
    delete *p;
}
