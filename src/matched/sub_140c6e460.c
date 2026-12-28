unsigned __int64 strlen(const char *);
#pragma intrinsic(strlen)
int sub_140c3c4b0(void *, void *, void *, const char *, unsigned __int64);
int sub_140c6e460(void *a, void *b, void *c, const char *s) {
    return sub_140c3c4b0(a, b, c, s, strlen(s));
}
