extern void sub_140843050(char *, char *);

char * sub_140298cf0(char *first, char *last, char *out)
{
    for (;
    first != last;
    first += 56) {
        sub_140843050(out, first);
        out += 56;
    }
    return out;
}
