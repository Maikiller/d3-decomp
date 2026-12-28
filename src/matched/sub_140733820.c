int sub_14077ccb0(void *);
typedef struct { char pad[0x18]; void *p; } S;
void sub_140733820(void *a, S *b, int *out)
{
    if (!b->p) *out = -1;
    else *out = sub_14077ccb0(b->p);
}
