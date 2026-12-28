unsigned __int64 sub_140c6e160(char *buf, unsigned __int64 n, unsigned int v)
{
    unsigned __int64 pos = 0;
    if (v / 10) {
        pos = sub_140c6e160(buf, n, v / 10);
        v %= 10;
    }
    if (pos < n) buf[pos] = (char)(v + '0');
    pos++;
    if (pos < n) buf[pos] = 0;
    return pos;
}
