typedef void (*Callback)(void);
extern Callback *sub_140663fb0(void);
extern void sub_140665230(void);
extern void sub_14066cd10(void);

Callback **sub_140663820(Callback **p)
{
    *p = sub_140663fb0();
    (*p)[0] = sub_140665230;
    (*p)[1] = sub_14066cd10;
    return p;
}
