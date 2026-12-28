typedef void (*Callback)(void);
extern Callback *sub_1405017b0(void);
extern void sub_140501d60(void);
extern void sub_1405049e0(void);

Callback **sub_140501770(Callback **p)
{
    *p = sub_1405017b0();
    (*p)[0] = sub_140501d60;
    (*p)[1] = sub_1405049e0;
    return p;
}
