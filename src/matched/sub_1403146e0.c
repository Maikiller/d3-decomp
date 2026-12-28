typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_140315480(void);
extern void sub_140113190(void);

Callback **sub_1403146e0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_140315480;
    (*p)[1] = sub_140113190;
    return p;
}
