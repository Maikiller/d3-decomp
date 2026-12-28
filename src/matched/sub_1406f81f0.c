struct I { char p0[0x20]; int lo; int p1; int hi; int p2; unsigned char flags; char p3[0x13]; int max; int p4; short bits; };
extern "C" int sub_140189ca0(void*, int*, __int64);
extern "C" int sub_140189db0(void*, void*, unsigned __int64);
extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char*);
extern "C" const char unk_140fd1b10[];
extern "C" int sub_140189fa0(void*, __int64*, __int64);
extern "C" int sub_1406f81f0(void* u, __int64* out, I* info, void* s)
{
    __int64 v;
    int r = sub_140189fa0(s, &v, info->bits);
    if (r)
        return r;
    if (info->flags & 0x10) {
        if ((v += *(__int64*)&info->lo) < *(__int64*)&info->lo || v > *(__int64*)&info->hi) {
            if (sub_140170f40(2, 3, 0))
                sub_140170df0(2, 3, 0, unk_140fd1b10);
            return 2;
        }
    }
    *out = (__int64)v;
    return 0;
}
