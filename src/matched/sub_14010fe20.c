extern char g_140fc6ead[];
const char *sub_14010fe20(const char *s)
{
    const char *r;
    int c;
    if (!s) return g_140fc6ead;
    r = s;
    for (c = *s++; c; c = *s++) {
        if (c == '/' || c == '\\') r = s;
    }
    return r;
}
