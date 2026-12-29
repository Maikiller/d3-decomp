extern void (*g_14185e730)(void *);
unsigned char sub_140e2c040(char *p)
{
    if (p[0x10]) g_14185e730(*(void **)p);
    return p[0x10];
}
