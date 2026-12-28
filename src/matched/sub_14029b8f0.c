extern void **sub_14019e900(void);
extern char g_1402a1f10, g_140113190;

void ***sub_14029b8f0(void ***self)
{
    *self = sub_14019e900();
    (*self)[0] = &g_1402a1f10;
    (*self)[1] = &g_140113190;
    return self;
}
