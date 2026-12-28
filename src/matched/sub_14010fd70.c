const char *sub_14010fd70(const char *s, char c, unsigned long long n)
{
    const char *end;
    if (s && c) {
        end = s + n;
        for (; s != end && *s; s++)
            if (c == *s) goto out;
        s = 0;
out:
        return s;
    }
    return 0;
}
