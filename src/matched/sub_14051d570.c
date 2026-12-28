typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_14051d6f0(void);
extern void sub_140113190(void);

Callback **sub_14051d570(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_14051d6f0;
    (*p)[1] = sub_140113190;
    return p;
}
