typedef void (*Callback)(void);
extern Callback *sub_14029bfe0(void);
extern void sub_1405c3b70(void);
extern void sub_140113190(void);

Callback **sub_1405c3a50(Callback **p)
{
    *p = sub_14029bfe0();
    (*p)[0] = sub_1405c3b70;
    (*p)[1] = sub_140113190;
    return p;
}
