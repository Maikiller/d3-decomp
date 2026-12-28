extern "C" __declspec(dllimport) __int64 _strtoi64(const char *, char **, int);
extern "C" void sub_14017b120(void *, __int64, int);
extern "C" void sub_14017a7b0(void *a, const char *s, int c)
{
    sub_14017b120(a, _strtoi64(s, 0, 10), c);
}
