extern "C" __declspec(dllimport) long strtol(const char *, char **, int);
extern "C" void sub_14017b0c0(void *, long, int);
extern "C" void sub_14017a800(void *a, const char *s, int c)
{
    sub_14017b0c0(a, strtol(s, 0, 10), c);
}
