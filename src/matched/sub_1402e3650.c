typedef void (*Callback)(void);
extern Callback *sub_1402e3af0(void);
extern void sub_1402e3d80(void);
extern void sub_1402ae5e0(void);

Callback **sub_1402e3650(Callback **p)
{
    *p = sub_1402e3af0();
    (*p)[0] = sub_1402e3d80;
    (*p)[1] = sub_1402ae5e0;
    return p;
}
