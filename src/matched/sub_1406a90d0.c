typedef void (*Callback)(void);
extern Callback *sub_1406a9460(void);
extern void sub_1406ab840(void);
extern void sub_1406af480(void);

Callback **sub_1406a90d0(Callback **p)
{
    *p = sub_1406a9460();
    (*p)[0] = sub_1406ab840;
    (*p)[1] = sub_1406af480;
    return p;
}
