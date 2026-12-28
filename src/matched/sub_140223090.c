extern void **sub_1402236b0(void);
extern char g_140223980, g_140113190;

void ***sub_140223090(void ***self)
{
    *self = sub_1402236b0();
    (*self)[0] = &g_140223980;
    (*self)[1] = &g_140113190;
    return self;
}
