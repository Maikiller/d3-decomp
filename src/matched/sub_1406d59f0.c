typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_1406d5a50(void);
extern void sub_140113190(void);

Callback **sub_1406d59f0(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_1406d5a50;
    (*p)[1] = sub_140113190;
    return p;
}
