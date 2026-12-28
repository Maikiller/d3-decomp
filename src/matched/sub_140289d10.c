extern void sub_140289cd0(char *);
extern char g_140291810;
extern int sub_140175420(char *);

char * sub_140289d10(char *self)
{
    sub_140289cd0(self);
    *(int *)(self + 8) = sub_140175420(&g_140291810);
    *(char **)(self + 16) = &g_140291810;
    return self;
}
