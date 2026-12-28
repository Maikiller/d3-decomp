typedef __int64 I;
extern "C" int sub_140175c80(I, I, int, I, I, I);
extern "C" bool sub_140466b40(const I *a, const I *b) {
    return sub_140175c80(a[0], a[1], 0, a[1], b[0], b[1]) != 0;
}
