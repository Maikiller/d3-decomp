unsigned long long strlen(const char *);
#pragma intrinsic(strlen)
unsigned long long sub_140110500(const char *s)
{
    if (!s) return 0;
    return strlen(s);
}
