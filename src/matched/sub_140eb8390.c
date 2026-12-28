extern int (*g_140fc1660)(void);
int sub_140eb8390(void) {
    int e = g_140fc1660();
    return e > 0 ? (unsigned short)e | 0x80070000 : e;
}
