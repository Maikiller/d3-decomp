extern void **sub_14019e900(void);
extern char g_14027ed70, g_140113190;

void ***sub_14027e5b0(void ***self)
{
    *self = sub_14019e900();
    (*self)[0] = &g_14027ed70;
    (*self)[1] = &g_140113190;
    return self;
}
