typedef void (*Callback)(void);
extern Callback *sub_140688130(void);
extern void sub_1406887b0(void);
extern void sub_140113190(void);

Callback **sub_140687c80(Callback **p)
{
    *p = sub_140688130();
    (*p)[0] = sub_1406887b0;
    (*p)[1] = sub_140113190;
    return p;
}
