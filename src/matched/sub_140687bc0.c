typedef void (*Callback)(void);
extern Callback *sub_1406880c0(void);
extern void sub_1406888f0(void);
extern void sub_1405fadd0(void);

Callback **sub_140687bc0(Callback **p)
{
    *p = sub_1406880c0();
    (*p)[0] = sub_1406888f0;
    (*p)[1] = sub_1405fadd0;
    return p;
}
