typedef struct { char pad[0x10]; unsigned __int64 end; unsigned __int64 cur; } D;
typedef struct { char pad[0x4c]; short n; } C;
void sub_14018a0c0(D *, int);
int sub_140731950(void *a, int *b, C *c, D *d)
{
    if (c->n + d->cur > d->end) return 0;
    sub_14018a0c0(d, *b);
    return 1;
}
