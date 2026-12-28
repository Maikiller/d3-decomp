void sub_14017dba0(char *, char *);
void sub_1403705c0(char *, char *);
char *sub_140370710(char *p, char *src)
{
    sub_14017dba0(p, src);
    sub_1403705c0(p + 0x18, src + 0x18);
    return p;
}
