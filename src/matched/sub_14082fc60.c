extern void (*g_140fc2240)(void *);

void sub_14082fc60(char **p)
{
    char *s = *p;
    *(void **)(s + 0x38) = *(void **)(s + 0x30);
    g_140fc2240(*(void **)(s + 0x30));
    *(void **)(s + 0x30) = 0;
    *(void **)(s + 0x38) = 0;
    *(void **)(s + 0x40) = 0;
}
