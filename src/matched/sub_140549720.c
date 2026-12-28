typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_14054ac20(void);
extern void sub_140113190(void);

Callback **sub_140549720(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_14054ac20;
    (*p)[1] = sub_140113190;
    return p;
}
