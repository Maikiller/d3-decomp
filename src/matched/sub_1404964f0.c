extern "C" int sub_1403eb1f0(void *);
extern "C" unsigned long g_141707b10;
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long);
extern "C" void *(*g_140fc18f0)(unsigned);
extern "C" void *sub_1401c47b0(void *, int);
extern "C" int sub_140737050(void *);
extern "C" void sub_140498850(void *, void *, int);
extern "C" void sub_1404964f0(void *self)
{
    int id = sub_1403eb1f0(self);
    if (id == -1) return;
    char *t = **(char ***)g_140fc18f0(g_141707b10);
    void **m = *(void ***)(t + 0x198);
    if (!m) return;
    void *o = sub_1401c47b0(*m, id);
    if (!o) return;
    sub_140498850(self, o, sub_140737050(o));
}
