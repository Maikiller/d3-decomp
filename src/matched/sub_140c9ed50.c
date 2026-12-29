extern void *(*g_140fc1728)(int, int, int, int);
int sub_140c9ed50(void **out) {
    void *p = g_140fc1728(0, 0, 0xffff, 0);
    if (!p) return 0x1c;
    *out = p;
    return 0;
}
