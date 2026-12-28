int sub_140110500(const char *);
void sub_140110c10(char *s)
{
    int n = sub_140110500(s);
    if (n) {
        char c = s[n - 1];
        if (c == '/' || c == '\\') s[n - 1] = 0;
    }
}
