void sub_14010e5b0(char *p, unsigned long long size, unsigned long long count, void (*fn)(void *))
{
    for (; count != 0; --count, p += size) fn(p);
}
