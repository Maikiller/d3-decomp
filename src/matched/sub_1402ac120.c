typedef struct Object Object;
typedef struct { void *slots[9]; void (*set)(Object *, int); } Table;
struct Object { Table *table; };
extern char sub_1415e1290;
extern int sub_14019cd20(void *);
extern Object *sub_1401983c0(void *);

void sub_1402ac120(int mode)
{
    if (sub_14019cd20(&sub_1415e1290)) {
        Object *item = sub_1401983c0(&sub_1415e1290);
        item->table->set(item, mode);
    }
}
