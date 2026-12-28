typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_140546e40(void);
extern void sub_140113190(void);

Callback **sub_140546d40(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_140546e40;
    (*p)[1] = sub_140113190;
    return p;
}
