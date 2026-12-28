extern void (*g_140fc2240)(void *);
void sub_140eb76c0(void **p)
{
    g_140fc2240(*p);
    *p = 0;
}
