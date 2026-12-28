typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_1403374f0(void);
extern void sub_140113190(void);

Callback **sub_1403366b0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_1403374f0;
    (*p)[1] = sub_140113190;
    return p;
}
