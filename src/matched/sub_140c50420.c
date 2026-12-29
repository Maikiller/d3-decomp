extern "C" int sub_140c492d0(void *, void *, unsigned __int64);
extern "C" bool sub_140c50420(void *a, unsigned __int64 n, void *b, unsigned __int64 m) {
    if (n == m)
        return sub_140c492d0(a, b, n) != 0;
    return false;
}
