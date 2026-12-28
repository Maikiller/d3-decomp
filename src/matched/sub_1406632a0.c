typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_140665140(void);
extern void sub_140113190(void);

Callback **sub_1406632a0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_140665140;
    (*p)[1] = sub_140113190;
    return p;
}
