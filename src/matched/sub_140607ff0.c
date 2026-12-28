typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_140609550(void);
extern void sub_140113190(void);

Callback **sub_140607ff0(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_140609550;
    (*p)[1] = sub_140113190;
    return p;
}
