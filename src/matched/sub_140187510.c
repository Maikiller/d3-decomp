int sub_14017d940(int);
typedef struct { char pad[0x44]; int n; char pad2[4]; unsigned short w; } S;
void sub_140187510(void *a, S *b)
{
    int n = b->n;
    int r = 0;
    if (n > 0) r = sub_14017d940(n) + 1;
    b->w = (unsigned short)r;
}
