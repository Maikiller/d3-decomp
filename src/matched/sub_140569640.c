typedef void (*Callback)(void);
extern Callback *sub_14019e930(void);
extern void sub_14056a160(void);
extern void sub_14019f0b0(void);

Callback **sub_140569640(Callback **p)
{
    *p = sub_14019e930();
    (*p)[0] = sub_14056a160;
    (*p)[1] = sub_14019f0b0;
    return p;
}
