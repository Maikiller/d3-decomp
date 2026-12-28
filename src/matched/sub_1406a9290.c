typedef void (*Callback)(void);
extern Callback *sub_1406a9570(void);
extern void sub_1406abaf0(void);
extern void sub_1406af4a0(void);

Callback **sub_1406a9290(Callback **p)
{
    *p = sub_1406a9570();
    (*p)[0] = sub_1406abaf0;
    (*p)[1] = sub_1406af4a0;
    return p;
}
