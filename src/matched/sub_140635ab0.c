extern void sub_140845270(char *, char *);

char * sub_140635ab0(char *first, char *last, char *out)
{
    for (;
    first != last;
    first += 56) {
        sub_140845270(out, first);
        out += 56;
    }
    return out;
}
