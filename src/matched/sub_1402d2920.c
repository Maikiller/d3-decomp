typedef struct { int id; void *data; } Record;
extern void sub_1402d2bd0(int, void **, int, void *);

void sub_1402d2920(Record *obj, int *key, void **value)
{
    sub_1402d2bd0(obj->id, &obj->data, *key, *value);
}
