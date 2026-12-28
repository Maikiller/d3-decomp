typedef struct { int id; void *data; } Record;
extern void sub_1402d1090(int, void **, int, void *);

void sub_1402ce330(Record *obj, int *key, void **value)
{
    sub_1402d1090(obj->id, &obj->data, *key, *value);
}
