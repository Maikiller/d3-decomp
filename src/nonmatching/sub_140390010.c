struct S { char pad[0xac]; unsigned max; };
unsigned f(S* s, unsigned n)
{
    if (n >= 16) return 8 < s->max ? 8 : s->max;
    if (n >= 8) return 4 < s->max ? 4 : s->max;
    if (n >= 4) return 4 < s->max ? 4 : s->max;
    unsigned k = n < 2 ? 1 : 2;
    return k < s->max ? k : s->max;
}
