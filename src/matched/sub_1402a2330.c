typedef struct { void **data; __int64 count; } Array;
extern void sub_140192d40(void **, void **, void **);

void sub_1402a2330(Array *array, unsigned index)
{
    void **pos = array->data + index;
    sub_140192d40(pos + 1, array->data + array->count, pos);
    --array->count;
}
