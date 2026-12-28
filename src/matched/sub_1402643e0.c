extern void **sub_1402644b0(void);
extern char g_1402646c0, g_140113190;

void ***sub_1402643e0(void ***self)
{
    *self = sub_1402644b0();
    (*self)[0] = &g_1402646c0;
    (*self)[1] = &g_140113190;
    return self;
}
