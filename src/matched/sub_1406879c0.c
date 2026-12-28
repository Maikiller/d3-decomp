typedef void (*Callback)(void);
extern Callback *sub_1402ad650(void);
extern void sub_140688880(void);
extern void sub_140113190(void);

Callback **sub_1406879c0(Callback **p)
{
    *p = sub_1402ad650();
    (*p)[0] = sub_140688880;
    (*p)[1] = sub_140113190;
    return p;
}
