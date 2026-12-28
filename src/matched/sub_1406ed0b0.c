extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
unsigned sub_1406ed0b0(void)
{
    char **p = *g_140fc18f0(g_141707b10);
    return (*(unsigned *)(*p + 0x30) >> 1) & 1;
}
