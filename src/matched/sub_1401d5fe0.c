typedef struct O { char a[0x18]; void *m; struct O *next; } O;
int F(void *m, int k);
void G(void *m, int k);
void sub_1401d5fe0(O *o, int k)
{
    while (!F(o->m, k)) {
        if (!o->next || k == 0x9e || k == 1) break;
        o = o->next;
    }
    G(o->m, k);
}
