typedef struct Object Object;
typedef struct { void *slots[37]; void (*set)(Object *, int); } Table;
struct Object { Table *table; };
extern int sub_14019cd20(void *);
extern Object *sub_140197c40(void *);

void sub_1402aa060(void *obj)
{
    if (sub_14019cd20(obj)) {
        Object *item = sub_140197c40(obj);
        item->table->set(item, 1);
    }
}
