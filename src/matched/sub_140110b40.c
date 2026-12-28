char sub_140110b40(const char *s)
{
    char c;
    if (s) {
        for (c = *s++; c; c = *s++) {
            if (c == '/' || c == '\\') return c;
        }
    }
    return '\\';
}
