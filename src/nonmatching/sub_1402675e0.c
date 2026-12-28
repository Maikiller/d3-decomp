extern void sub_1401eaff0(char *);
extern void sub_1402680c0(char *);
extern char g_14103bc90;

char * sub_1402675e0(char *self)
{
    sub_1401eaff0(self);
    *(void **)self = &g_14103bc90;
    sub_1402680c0(self);
    return self;
}
