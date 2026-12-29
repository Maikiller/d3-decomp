extern int (*g_140fc15e0)(char *, int);
extern int (*g_140fc15d8)(char *, int);
char *sub_140129fd0(char *, int);
void sub_14010fb00(char *, char *, int);
void sub_140125370(char *, char *);

bool sub_140125420(char *p, char *out)
{
    if (g_140fc15e0(p, 0x1c) || g_140fc15d8(p + 0x18, 0x104))
        return false;
    sub_14010fb00(out + 0x10c, sub_140129fd0(p + 0x18, 0x100), 0x100);
    *(int *)(out + 0x220) = *(int *)(p + 0x14);
    sub_140125370(p, out);
    return true;
}
