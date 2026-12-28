typedef void (*Callback)(void);
extern Callback *sub_14040c200(void);
extern void sub_14040c250(void);
extern void sub_140113190(void);

Callback **sub_14040c150(Callback **p)
{
    *p = sub_14040c200();
    (*p)[0] = sub_14040c250;
    (*p)[1] = sub_140113190;
    return p;
}
