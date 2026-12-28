typedef void (*Callback)(void);
extern Callback *sub_14042d640(void);
extern void sub_140482990(void);
extern void sub_140113190(void);

Callback **sub_1404824f0(Callback **p)
{
    *p = sub_14042d640();
    (*p)[0] = sub_140482990;
    (*p)[1] = sub_140113190;
    return p;
}
