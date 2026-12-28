typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_14030f0a0(void);
extern void sub_140113190(void);

Callback **sub_14030dfb0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_14030f0a0;
    (*p)[1] = sub_140113190;
    return p;
}
