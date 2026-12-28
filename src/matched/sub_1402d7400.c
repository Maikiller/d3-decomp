typedef void (*Callback)(void);
extern Callback *sub_1402d74c0(void);
extern void sub_1402d9720(void);
extern void sub_1402da220(void);

Callback **sub_1402d7400(Callback **p)
{
    *p = sub_1402d74c0();
    (*p)[0] = sub_1402d9720;
    (*p)[1] = sub_1402da220;
    return p;
}
