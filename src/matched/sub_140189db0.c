extern "C" int sub_140189c80(void *);
extern "C" int sub_140189d40(void *, unsigned int *, int);
extern "C" int sub_140189db0(void *r, char *out, unsigned __int64 n)
{
    unsigned int u;
    int e = sub_140189c80(r);
    if (e)
        return e;
    while (n > 4) {
        e = sub_140189d40(r, &u, 0x20);
        if (e)
            return e;
        if (!(out[0] = (char)(u >> 24))) return 2;
        if (!(out[1] = (char)(u >> 16))) return 2;
        if (!(out[2] = (char)(u >> 8))) return 2;
        if (!(out[3] = (char)u)) return 2;
        n -= 4;
        out += 4;
    }
    while (n) {
        e = sub_140189d40(r, &u, 8);
        if (e)
            return e;
        if (!u) return 2;
        *out++ = (char)u;
        n--;
    }
    *out = 0;
    return 0;
}
