extern void **sub_14029bfe0(void);
extern char g_1402a1f40, g_140113190;

void ***sub_14029b9b0(void ***self)
{
    *self = sub_14029bfe0();
    (*self)[0] = &g_1402a1f40;
    (*self)[1] = &g_140113190;
    return self;
}
