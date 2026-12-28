typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_14040c270(void);
extern void sub_140113190(void);

Callback **sub_14040c050(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_14040c270;
    (*p)[1] = sub_140113190;
    return p;
}
