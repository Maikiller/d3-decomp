typedef unsigned __int64 Size;
extern Size sub_140c1d950(char *, Size, const char *);
extern Size sub_140b9a1d0(char *, Size, void *);

Size sub_140bafe30(char *buf, Size size, const char **prefix, void *data) {
    Size len = sub_140c1d950(buf, size, *prefix);
    if (len < size) {
        buf += len;
        size -= len;
    } else {
        size = 0;
    }
    return len + sub_140b9a1d0(buf, size, data);
}
