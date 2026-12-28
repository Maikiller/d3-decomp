typedef void (*Callback)(void);
extern Callback *sub_14064e810(void);
extern void sub_14064f2d0(void);
extern void sub_1402a43b0(void);

Callback **sub_14064e470(Callback **p)
{
    *p = sub_14064e810();
    (*p)[0] = sub_14064f2d0;
    (*p)[1] = sub_1402a43b0;
    return p;
}
