extern char sub_14010fcf0(void *, const char *);
__declspec(dllimport) long __cdecl strtol(const char *, char **, int);
extern void sub_14017b060(void *, char, int);
extern const char g_140fce358[], g_140fce360[];
void sub_14017a700(void *a, const char *s, int n)
{
    char v;
    if (sub_14010fcf0((void *)s, g_140fce358)) v = 1;
    else if (sub_14010fcf0((void *)s, g_140fce360)) v = 0;
    else v = strtol(s, 0, 10) != 0;
    sub_14017b060(a, v, n);
}
