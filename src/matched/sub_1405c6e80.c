typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_1405c6ff0(void);
extern void sub_140113190(void);

Callback **sub_1405c6e80(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_1405c6ff0;
    (*p)[1] = sub_140113190;
    return p;
}
