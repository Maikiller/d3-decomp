typedef void (*Callback)(void);
extern Callback *sub_140208ca0(void);
extern void sub_14020a760(void);
extern void sub_14020f840(void);

Callback **sub_140208af0(Callback **p)
{
    *p = sub_140208ca0();
    (*p)[0] = sub_14020a760;
    (*p)[1] = sub_14020f840;
    return p;
}
