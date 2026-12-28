typedef struct { char pad[0x10]; unsigned __int64 end; unsigned __int64 cur; } D;
typedef struct { char pad[0x60]; int n; } C;
void sub_14018a2a0(D *, int);
int sub_1406f8d10(void *a, int *b, C *c, D *d)
{
    if (d->cur == d->end) return 0;
    sub_14018a2a0(d, (*b >> c->n) & 1);
    return 1;
}
