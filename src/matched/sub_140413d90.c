void G(void *s, int v, int f);
__forceinline int Clamp(int v, int lo, int hi)
{
    if (v < lo)
        return lo;
    return v > hi ? hi : v;
}
void sub_140413d90(char *self, int d)
{
    G(self, Clamp(*(int *)(self + 0xa68) + d, *(int *)(self + 0xa60), *(int *)(self + 0xa64)), 1);
}
