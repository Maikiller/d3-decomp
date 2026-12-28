typedef struct { void *data; int count; } Range;
extern void sub_1402a6c60(void *, int, int, void *);

void sub_1402a2240(Range *range, int *key, void *out)
{
    sub_1402a6c60(range->data, range->count, *key, out);
}
