extern void sub_1401eaf60(char *);
extern void sub_1402680e0(char *, char *);
extern char g_14103bca8;

char * sub_140267610(char *self, char *src)
{
    sub_1401eaf60(self);
    *(void **)self = &g_14103bca8;
    sub_1402680e0(self, src);
    return self;
}
