extern void **sub_14029c0a0(void);
extern char g_1402a2100, g_140113190;

void ***sub_14029b9f0(void ***self)
{
    *self = sub_14029c0a0();
    (*self)[0] = &g_1402a2100;
    (*self)[1] = &g_140113190;
    return self;
}
