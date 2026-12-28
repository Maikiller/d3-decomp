int sub_140781080(void *);
typedef struct { char pad[0x18]; void *p; } S;
void sub_140733550(void *a, S *b, int *out)
{
    if (!b->p) *out = -1;
    else *out = sub_140781080(b->p);
}
