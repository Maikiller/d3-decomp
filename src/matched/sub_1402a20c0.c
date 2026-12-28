typedef struct { void *data; int count; } Range;
extern void sub_1402a6750(void *, int, int, void *, void *);

void sub_1402a20c0(Range *range, int key, void *arg, void *out)
{
    sub_1402a6750(range->data, range->count, key, arg, out);
}
