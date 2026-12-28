extern int (*g_140fc1810)(void *, void *, int, int);
int sub_140c9ecd0(void *p, void *arg) {
    return g_140fc1810(p, arg, 0, 0) == -1 ? 0xd : 0;
}
