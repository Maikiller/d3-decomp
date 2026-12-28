typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_140479c70(void);
extern void sub_140113190(void);

Callback **sub_140478790(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_140479c70;
    (*p)[1] = sub_140113190;
    return p;
}
