extern void sub_140c74374(char *, void *, unsigned __int64);

int sub_140c5b4e0(void *src, unsigned __int64 len, char *buf, __int64 pos, int index)
{
    __int64 offset = index;
    if (len > 0xffff)
        return 1;
    buf[offset + 8] |= 0x80;
    buf[pos + 1] = (char)len;
    buf[pos] = (char)(len >> 8);
    sub_140c74374(buf + pos + 2, src, len);
    return 0;
}
