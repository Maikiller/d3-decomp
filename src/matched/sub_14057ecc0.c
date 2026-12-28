extern void sub_140189c50(void **, int);
extern float sub_14057dad0(char *, void **);
extern void sub_14057ed20(char *, float, void *, void *);
void sub_14057ecc0(char *p, int n, int stride, void *dst, void *arg)
{
    float value;
    if (*(int *)p == 1 && (*(int **)(p + 0x20))[0] == (*(int **)(p + 0x20))[1])
        value = 0;
    else {
        void *index;
        sub_140189c50(&index, n * stride);
        value = sub_14057dad0(p, &index);
    }
    sub_14057ed20(p, value, dst, arg);
}
