extern "C" char g_141414e30;
extern "C" int sub_140c42590(void **, const void *, unsigned);
extern "C" void sub_140c429b0(void *, void *);
extern "C" int sub_140c629f0(void *p, void *unused) {
    void *data;
    int result = sub_140c42590(&data, &g_141414e30, 0);
    if (!result)
        sub_140c429b0(p, data);
    return result;
}
