typedef struct Service Service;
typedef struct { void *slots[9]; void (*set)(Service *, int); } Table;
struct Service { Table *table; };
typedef struct { void *reserved, *item; int valid; } Handle;
extern int sub_14019cd20(void *);
extern Service *sub_1401983c0(void *);

void sub_1402ce0c0(Handle *obj, int id)
{
    if (obj->valid) {
        void *item = obj->item;
        if (sub_14019cd20(item)) {
            Service *service = sub_1401983c0(item);
            service->table->set(service, id);
        }
    }
}
