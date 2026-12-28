typedef struct { char pad[0x18]; int ref; } O;
extern void sub_14058d6b0(O *o);
extern void sub_140175470(void *p, unsigned __int64 size);

int sub_1405902a0(O *o)
{
    int r = --o->ref;
    if (o->ref == 0) {
        sub_14058d6b0(o);
        sub_140175470(o, 0x20);
    }
    return r;
}
