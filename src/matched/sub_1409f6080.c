extern void *sub_140c74374(void *, const void *, unsigned __int64);

short *sub_1409f6080(short *out, const short *src, unsigned __int64 count) {
    sub_140c74374(out, src, count * 2);
    return out + count;
}
