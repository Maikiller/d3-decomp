typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_14020a890(void);
extern void sub_140113190(void);

Callback **sub_140208470(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_14020a890;
    (*p)[1] = sub_140113190;
    return p;
}
