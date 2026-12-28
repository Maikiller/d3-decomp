typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_14048a2a0(void);
extern void sub_140113190(void);

Callback **sub_140489e60(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_14048a2a0;
    (*p)[1] = sub_140113190;
    return p;
}
