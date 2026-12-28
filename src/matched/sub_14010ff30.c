const char *sub_14010ff30(const char *s, unsigned char c, unsigned long long n)
{
    const char *r, *end;
    unsigned char k;
    if (s && c) {
        r = 0;
        end = s + n;
        while (s != end && (k = *s) != 0) {
            if (c == k) r = s;
            s++;
        }
        return r;
    }
    return 0;
}
