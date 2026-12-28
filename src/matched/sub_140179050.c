typedef struct R { void *p; } R;
extern R *sub_140178e10(void *out, void *in);
extern void sub_140179000(void *, int);
void sub_140179050(void *a, int b)
{
    void *tmp;
    sub_140179000(sub_140178e10(&tmp, a)->p, b);
}
