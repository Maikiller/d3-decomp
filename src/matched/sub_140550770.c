typedef void (*Callback)(void);
extern Callback *sub_1405507b0(void);
extern void sub_140550810(void);
extern void sub_140113190(void);

Callback **sub_140550770(Callback **p)
{
    *p = sub_1405507b0();
    (*p)[0] = sub_140550810;
    (*p)[1] = sub_140113190;
    return p;
}
