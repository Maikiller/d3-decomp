extern void sub_140289c50(char *);
extern char g_140291a10;
extern int sub_140175420(char *);

char * sub_140289c90(char *self)
{
    sub_140289c50(self);
    *(int *)(self + 8) = sub_140175420(&g_140291a10);
    *(char **)(self + 16) = &g_140291a10;
    return self;
}
