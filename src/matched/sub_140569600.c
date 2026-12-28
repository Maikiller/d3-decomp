typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_14056a150(void);
extern void sub_140113190(void);

Callback **sub_140569600(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_14056a150;
    (*p)[1] = sub_140113190;
    return p;
}
