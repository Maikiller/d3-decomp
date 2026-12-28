typedef struct { int *data; __int64 count; } Array;
extern void sub_1402d2940(int *, int *, void *);

void sub_1402d2950(Array *a, void *arg)
{
    sub_1402d2940(a->data, a->data + a->count, arg);
}
