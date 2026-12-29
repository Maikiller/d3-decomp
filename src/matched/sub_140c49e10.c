int sub_140c7438c(char *, char *, unsigned __int64);
unsigned __int64 sub_140c49e10(char *a, unsigned __int64 n, char *b, unsigned __int64 m) {
    if (n == m) {
        return sub_140c7438c(a, b, n) == 0;
    }
    return 0;
}
