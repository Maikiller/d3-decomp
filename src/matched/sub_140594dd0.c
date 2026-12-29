extern int g_1416f52d4;
extern void sub_140594ae0(void*,void*);

void sub_140594dd0(void *p, void *q)
{
    struct { int type;
    void *ptr;
    __int64 field;
    void *data;
    int id;
    } args;
    args.type = 2;
    args.ptr = 0;
    args.data = q;
    args.id = g_1416f52d4;
    sub_140594ae0(p,&args);
}
