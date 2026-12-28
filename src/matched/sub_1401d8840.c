extern int g_141707b10;
extern void ***(*g_140fc18f0)(int);
extern void sub_1401c4770(void *, unsigned short);

void sub_1401d8840(unsigned code)
{
    void **table = **g_140fc18f0(g_141707b10);
    sub_1401c4770(*(void **)table[0x33], (unsigned short)code);
}
