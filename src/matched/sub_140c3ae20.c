extern char * g_141414a30;
int sub_140c3ca30(int);
typedef int (*Action)(char *, char *);
int sub_140c3ae20(char * p, char * q) {
    int result = sub_140c3ca30(0);
    if (!result) result = (*(Action *)(g_141414a30 + 0x80))(p, q);
    return result;
}
