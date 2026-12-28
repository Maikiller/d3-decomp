extern void **sub_1402236b0(void);
extern char g_1402239f0, g_140113190;

void ***sub_140223450(void ***self)
{
    *self = sub_1402236b0();
    (*self)[0] = &g_1402239f0;
    (*self)[1] = &g_140113190;
    return self;
}
