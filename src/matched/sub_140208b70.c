typedef void (*Callback)(void);
extern Callback *sub_140208da0(void);
extern void sub_14020a7c0(void);
extern void sub_14020f8c0(void);

Callback **sub_140208b70(Callback **p)
{
    *p = sub_140208da0();
    (*p)[0] = sub_14020a7c0;
    (*p)[1] = sub_14020f8c0;
    return p;
}
