extern void sub_1407f79d0(char *, char *);

char * sub_140664c10(char *first, char *last, char *out)
{
    for (;
    first != last;
    first += 56) {
        sub_1407f79d0(out, first);
        out += 56;
    }
    return out;
}
