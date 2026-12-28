void sub_1401874f0(void *self, const char *s, void *x, char *base, unsigned off)
{
    char *d = base + off;
    char c;
    do {
        c = *s;
        *d++ = c;
        s++;
    } while (c);
}
