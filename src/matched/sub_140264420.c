extern void **sub_1402644b0(void);
extern char g_140264710, g_140113190;

void ***sub_140264420(void ***self)
{
    *self = sub_1402644b0();
    (*self)[0] = &g_140264710;
    (*self)[1] = &g_140113190;
    return self;
}
