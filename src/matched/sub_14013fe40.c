extern void sub_140175be0(void *);
extern bool sub_14011a9c0(void *);
bool f(void *a, void ***b) {
    sub_140175be0(b[1][10]);
    b[1][10] = 0;
    if (!sub_14011a9c0(b[1][9])) return false;
    b[1][9] = 0;
    return true;
}
