void *sub_140c74374(void *, const void *, unsigned __int64);

char *sub_140af86f0(void *src, int len, char *dst)
{
    sub_140c74374(dst, src, len);
    return dst + len;
}
