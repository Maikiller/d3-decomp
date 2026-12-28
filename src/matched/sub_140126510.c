extern int (*query)(void *, unsigned __int64);
bool f(short *a) {
    return !query(a, 64) && *a == 0x5a4d;
}
