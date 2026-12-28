typedef void (*Callback)(void);
extern Callback *sub_1402e3b60(void);
extern void sub_1406d7e00(void);
extern void sub_140113190(void);

Callback **sub_1406d7cb0(Callback **p)
{
    *p = sub_1402e3b60();
    (*p)[0] = sub_1406d7e00;
    (*p)[1] = sub_140113190;
    return p;
}
