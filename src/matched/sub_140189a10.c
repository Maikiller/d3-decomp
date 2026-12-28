__declspec(dllimport) int __cdecl strcmp_i(const char *, const char *);
struct E { int id; const char *name; };
int sub_140189a10(const char *key, E *t)
{
    if (t) {
        int i = 0;
        for (; t[i].name; i++)
            if (strcmp_i(t[i].name, key) == 0)
                return t[i].id;
    }
    return -1;
}
