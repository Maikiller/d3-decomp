typedef unsigned __int64 u64;
extern "C" int sub_14089db30(void *, void *, int, int, void *);
extern "C" bool sub_14010fb50(void *, void *, u64 *);
extern "C" int sub_14080a130(int kind, void *a, void *b, int check, int extra)
{
    
    int r = sub_14089db30(a, b, (kind != 0) + 0xe, extra, 0);
    if (r == 3 || r == 4)
        return r;
    u64 size = 0;
    if (!sub_14010fb50(a, b, &size))
        return 3;
    if (check) {
        if (size < 2)
            return 1;
        return size > 6 ? 2 : 0;
    }
    return 0;
}
