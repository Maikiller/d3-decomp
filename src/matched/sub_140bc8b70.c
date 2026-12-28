unsigned __int64 strlen(const char *);
int sub_140c1fb60(const char *, unsigned __int64, void *, int *);
int sub_140bc8b70(const char *s, void *p) {
    int tmp;
    return sub_140c1fb60(s, strlen(s), p, &tmp);
}
