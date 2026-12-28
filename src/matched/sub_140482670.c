typedef void (*Callback)(void);
extern Callback *sub_140482760(void);
extern void sub_1404829b0(void);
extern void sub_140113190(void);

Callback **sub_140482670(Callback **p)
{
    *p = sub_140482760();
    (*p)[0] = sub_1404829b0;
    (*p)[1] = sub_140113190;
    return p;
}
