extern void (*g_140fc2240)(void *);
void sub_140e998b0(void *);
void sub_140e9a120(char *p)
{
    g_140fc2240(*(void **)(p + 0x48));
    sub_140e998b0(p);
}
