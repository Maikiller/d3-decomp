extern "C" int sub_140c7438c(const char *, const char *, unsigned __int64);
extern "C" const char *sub_140c02b20(const char *a, const char *b, const char *c)
{
    if (sub_140c7438c(a, b, 9) < 0) {
        if (sub_140c7438c(b, c, 9) < 0)
            return b;
        if (sub_140c7438c(a, c, 9) < 0)
            return c;
        return a;
    } else {
        if (sub_140c7438c(a, c, 9) < 0)
            return a;
        if (sub_140c7438c(b, c, 9) < 0)
            return c;
        return b;
    }
}
