extern void **sub_14029c1b0(void);
extern char g_1402a20a0, g_140113190;

void ***sub_14029ba30(void ***self)
{
    *self = sub_14029c1b0();
    (*self)[0] = &g_1402a20a0;
    (*self)[1] = &g_140113190;
    return self;
}
