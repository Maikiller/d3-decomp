typedef struct { void **data; __int64 count; } Array;
extern void **sub_1402a21d0(void **, void **, void *);
extern int sub_1402a21c0(void **, void **);

int sub_1402a2360(Array *array, void *key)
{
    void **begin = array->data;
    void **end = begin + array->count;
    void **pos = sub_1402a21d0(begin, end, key);
    if (pos != end)
        return sub_1402a21c0(begin, pos);
    return -1;
}
