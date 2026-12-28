typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_1402e3d70(void);
extern void sub_140113190(void);

Callback **sub_1402e35d0(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_1402e3d70;
    (*p)[1] = sub_140113190;
    return p;
}
