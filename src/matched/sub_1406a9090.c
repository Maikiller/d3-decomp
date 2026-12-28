typedef void (*Callback)(void);
extern Callback *sub_1406a9400(void);
extern void sub_1406ab7d0(void);
extern void sub_1406af460(void);

Callback **sub_1406a9090(Callback **p)
{
    *p = sub_1406a9400();
    (*p)[0] = sub_1406ab7d0;
    (*p)[1] = sub_1406af460;
    return p;
}
