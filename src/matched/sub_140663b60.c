typedef void (*Callback)(void);
extern Callback *sub_1406641a0(void);
extern void sub_140665460(void);
extern void sub_14066cd60(void);

Callback **sub_140663b60(Callback **p)
{
    *p = sub_1406641a0();
    (*p)[0] = sub_140665460;
    (*p)[1] = sub_14066cd60;
    return p;
}
