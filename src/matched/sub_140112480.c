typedef struct { char pad[0x28]; unsigned int f; } S;
unsigned char sub_140112480(S *s)
{
    unsigned char b;
    if (!s) return 0;
    b = (unsigned char)(s->f >> 31);
    return b ^ 1;
}
