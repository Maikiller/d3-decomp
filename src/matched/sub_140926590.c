void *sub_140c74392(void *, int, unsigned __int64);
char *sub_140926590(char *dst, unsigned __int64 size, unsigned char value) {
    if (!size) return dst;
    sub_140c74392(dst, value, size);
    return dst + size;
}
