typedef void (*Callback)(void);
extern Callback *sub_140608b70(void);
extern void sub_1406093a0(void);
extern void sub_140113190(void);

Callback **sub_140608430(Callback **p)
{
    *p = sub_140608b70();
    (*p)[0] = sub_1406093a0;
    (*p)[1] = sub_140113190;
    return p;
}
