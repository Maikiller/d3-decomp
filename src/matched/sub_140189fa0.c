extern "C" int sub_140189ca0(void *, void *, unsigned __int64);
extern "C" int sub_140189fa0(void *r, unsigned __int64 *out, unsigned __int64 n)
{
    *out = 0;
    while (n) {
        unsigned int t = 0;
        unsigned __int64 k = n > 0x20 ? 0x20 : n;
        int e = sub_140189ca0(r, &t, k);
        if (e)
            return e;
        *out = (*out << k) | t;
        n -= k;
    }
    return 0;
}
