struct E { int k; const char *v; };
extern const char s_189b20a[], s_189b20b[];
const char *sub_140189b20(int k, const struct E *t)
{
    int i;
    if (!t) return s_189b20a;
    for (i = 0; t[i].v; i++)
        if (t[i].k == k) return t[i].v;
    return s_189b20b;
}
