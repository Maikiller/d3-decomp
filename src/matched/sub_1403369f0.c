typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_1403375a0(void);
extern void sub_140113190(void);

Callback **sub_1403369f0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_1403375a0;
    (*p)[1] = sub_140113190;
    return p;
}
