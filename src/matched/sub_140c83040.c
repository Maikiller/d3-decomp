int sub_140ca6bb0(void*, int, const char*, ...);
int sub_140c83040(void *p, int n, unsigned __int64 *q) {
    if (q) return sub_140ca6bb0(p, n, "%p:%llu", q, *q);
    return sub_140ca6bb0(p, n, "%p", 0);
}
