bool sub_140446850(char *, char *, int);
void sub_14044a9e0(void);

void sub_140449f80(char *p)
{
    char *base = *(char **)p;
    if (sub_140446850(base, base + 48 * *(unsigned __int64 *)(p + 0x8), 0))
        sub_14044a9e0();
}
