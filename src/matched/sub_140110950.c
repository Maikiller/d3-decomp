void sub_140c7437a(void *, const void *, unsigned long long);
void sub_140c74374(void *, const void *, unsigned long long);
void sub_140110950(char *d, const char *s, unsigned long long n)
{
    if (d < s + n && d + n > s) sub_140c7437a(d, s, n);
    else sub_140c74374(d, s, n);
}
