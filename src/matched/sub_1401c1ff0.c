typedef struct E { char p[0x18]; void *a; int b; } E;
E *sub_1401bf7c0(void*, int);
void sub_1401c2150(void*, int);
void sub_1401c19c0(void*, int);
void sub_1401c22e0(void*, int);
void sub_1401c1ff0(char *o)
{
    int t = *(int*)(o + 0x30);
    int i;
    for (i = 0; i < *(int*)(o + 0x20); i++) {
        E *e = sub_1401bf7c0(o + 0x18, i);
        switch (t) {
        case 2: sub_1401c2150(e->a, e->b); break;
        case 1: sub_1401c19c0(e->a, e->b); break;
        case 0: sub_1401c22e0(e->a, e->b); break;
        }
    }
}
