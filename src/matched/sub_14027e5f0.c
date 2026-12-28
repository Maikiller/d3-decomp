extern void **sub_14019e900(void);
extern char g_14027ed80, g_140113190;

void ***sub_14027e5f0(void ***self)
{
    *self = sub_14019e900();
    (*self)[0] = &g_14027ed80;
    (*self)[1] = &g_140113190;
    return self;
}
