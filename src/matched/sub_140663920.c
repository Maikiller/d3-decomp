typedef void (*Callback)(void);
extern Callback *sub_1402e3b60(void);
extern void sub_140665240(void);
extern void sub_140113190(void);

Callback **sub_140663920(Callback **p)
{
    *p = sub_1402e3b60();
    (*p)[0] = sub_140665240;
    (*p)[1] = sub_140113190;
    return p;
}
