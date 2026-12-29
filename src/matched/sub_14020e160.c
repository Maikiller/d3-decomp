extern "C" void sub_14049e7c0(void *);
extern "C" void sub_14020b7b0(void *);
extern "C" void sub_14049f010(void *, const char *, void *);
extern "C" void sub_140520690(const char *, int, void *, int);
struct Inner {
    char d[0x20];
    ~Inner() { sub_14020b7b0(this); }
};
struct Mid {
    Inner i;
    ~Mid() {}
};
struct Params {
    Mid m;
    Params() { sub_14049e7c0(this); }
};
extern "C" void sub_14020e160(void **p, int code)
{
    if (code) {
        Params a;
        sub_14049f010(&a, "playerName", *p);
        sub_140520690("Error_Clan_Invite", code, &a, 0);
    }
}
