extern void **sub_14029bf30(void);
extern char g_1402a1f20, g_140113190;

void ***sub_14029b930(void ***self)
{
    *self = sub_14029bf30();
    (*self)[0] = &g_1402a1f20;
    (*self)[1] = &g_140113190;
    return self;
}
