extern void sub_14027e5f0(char *);
extern char g_140286010;
extern int sub_140175420(char *);

char * sub_14027e630(char *self)
{
    sub_14027e5f0(self);
    *(int *)(self + 8) = sub_140175420(&g_140286010);
    *(char **)(self + 16) = &g_140286010;
    return self;
}
