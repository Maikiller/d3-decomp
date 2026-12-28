extern "C" __declspec(dllimport) unsigned __int64 _strtoui64(const char *, char **, int);
extern "C" void sub_14017b120(void *, unsigned __int64, int);
extern "C" void sub_14017a840(void *a, const char *s, int c)
{
    sub_14017b120(a, _strtoui64(s, 0, 10), c);
}
