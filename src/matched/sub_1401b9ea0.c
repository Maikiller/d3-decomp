typedef struct { char p[0x218]; char q[0x18]; int flag; char r[4]; } S;
typedef struct { char p[0x14]; int count; char q[8]; S* items; } O;
extern void sub_1401b1480(void*);
extern void sub_1401ab5f0(O*, int);
extern void sub_1401ab560(O*, int);
extern void sub_1406fcb30(void*, O*);
void sub_1401b9ea0(void* a, O* o)
{
    int i;
    for (i = 0; i < o->count; i++) {
        S* s = &o->items[i];
        if (s->flag) {
            sub_1401b1480(s->q);
            sub_1401ab5f0(o, i);
            sub_1401ab560(o, i);
            s->flag = 0;
        }
    }
    sub_1406fcb30(a, o);
}
