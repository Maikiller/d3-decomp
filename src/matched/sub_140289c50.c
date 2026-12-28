extern void **sub_14019e900(void);
extern char g_140289f00, g_140113190;

void ***sub_140289c50(void ***self)
{
    *self = sub_14019e900();
    (*self)[0] = &g_140289f00;
    (*self)[1] = &g_140113190;
    return self;
}
