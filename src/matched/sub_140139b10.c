extern int (*g_140fc2690)(void *);
int sub_140139b10(void *p, int divisor)
{
    return g_140fc2690(p) % divisor;
}
