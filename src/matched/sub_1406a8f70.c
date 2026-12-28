typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_1406ab9f0(void);
extern void sub_140113190(void);

Callback **sub_1406a8f70(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_1406ab9f0;
    (*p)[1] = sub_140113190;
    return p;
}
