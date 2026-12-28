void sub_1406fcb30(void *, void *);
void sub_1401756f0(void *, int);
typedef struct { char pad[8]; volatile unsigned int f; char pad2[12]; void *p; } S;
void sub_14071bf40(void *a, S *b)
{
    sub_1406fcb30(a, b);
    if (b->f & 4) { sub_1401756f0(b->p, 0); b->p = 0; }
}
