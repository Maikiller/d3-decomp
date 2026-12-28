struct I { char p0[0x20]; int lo; int p1; int hi; int p2; unsigned char flags; char p3[0x13]; int max; int p4; short bits; };
extern "C" int sub_140189ca0(void*, int*, __int64);
extern "C" int sub_140189db0(void*, void*, unsigned __int64);
extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char*);
extern "C" const char unk_140fd1b10[];
extern "C" int sub_1406f7f60(void* u, void* out, I* info, void* s)
{
    int v;
    int r = sub_140189ca0(s, &v, info->bits);
    if (r)
        return r;
    if (v >= info->max) {
        if (sub_140170f40(2, 3, 0))
            sub_140170df0(2, 3, 0, unk_140fd1b10);
        return 2;
    }
    return sub_140189db0(s, out, (unsigned)v);
}
