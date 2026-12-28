typedef void (*Callback)(void);
extern Callback *sub_140688130(void);
extern void sub_140688790(void);
extern void sub_140113190(void);

Callback **sub_140687c00(Callback **p)
{
    *p = sub_140688130();
    (*p)[0] = sub_140688790;
    (*p)[1] = sub_140113190;
    return p;
}
