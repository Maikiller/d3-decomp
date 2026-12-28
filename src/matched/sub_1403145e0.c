typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_1403154e0(void);
extern void sub_140113190(void);

Callback **sub_1403145e0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_1403154e0;
    (*p)[1] = sub_140113190;
    return p;
}
