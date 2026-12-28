extern void **sub_1402236b0(void);
extern char g_140223a50, g_140113190;

void ***sub_140223590(void ***self)
{
    *self = sub_1402236b0();
    (*self)[0] = &g_140223a50;
    (*self)[1] = &g_140113190;
    return self;
}
