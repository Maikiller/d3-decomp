typedef __int64 I;
extern "C" int sub_140a81a40(I, I, int, I, I, I);
extern "C" bool sub_140a813d0(const I *a, const I *b) {
    return sub_140a81a40(a[0], a[1], 0, a[1], b[0], b[1]) != 0;
}
