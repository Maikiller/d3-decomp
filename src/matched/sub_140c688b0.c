int sub_140c34a90(char *, char *, unsigned __int64);
unsigned __int64 sub_140c688b0(char *data, unsigned __int64 size, unsigned __int64 count, char *p) {
    unsigned __int64 bytes = size * count;
    return sub_140c34a90(p, data, bytes) ? 0 : bytes;
}
