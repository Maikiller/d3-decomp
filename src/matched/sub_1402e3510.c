typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_1402e3d40(void);
extern void sub_140113190(void);

Callback **sub_1402e3510(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_1402e3d40;
    (*p)[1] = sub_140113190;
    return p;
}
