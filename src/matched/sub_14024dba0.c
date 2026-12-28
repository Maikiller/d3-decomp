extern void sub_14017dac0(char *, char *);
extern char g_14103ac60;
extern char g_14103ac78;

char * sub_14024dba0(char *self, int value)
{
    sub_14017dac0(self, value ? &g_14103ac60 : &g_14103ac78);
    return self;
}
