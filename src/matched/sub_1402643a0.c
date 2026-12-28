typedef void (*Callback)(void);
extern Callback *sub_140264470(void);
extern void sub_1402646e0(void);
extern void sub_140113190(void);

Callback **sub_1402643a0(Callback **p)
{
    *p = sub_140264470();
    (*p)[0] = sub_1402646e0;
    (*p)[1] = sub_140113190;
    return p;
}
