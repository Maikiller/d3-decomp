typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_140309290(void);
extern void sub_140113190(void);

Callback **sub_1403091d0(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_140309290;
    (*p)[1] = sub_140113190;
    return p;
}
