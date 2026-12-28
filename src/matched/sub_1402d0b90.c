typedef struct Service Service;
typedef struct { void *slots[9]; void (*set)(Service *, int); } Table;
struct Service { Table *table; };
extern void sub_1402cf470(void);
extern void sub_1402cf1c0(void);
extern char sub_1415b3660;
extern int sub_14019cd20(void *);
extern Service *sub_1401983c0(void *);

void sub_1402d0b90(void)
{
    sub_1402cf470();
    sub_1402cf1c0();
    if (sub_14019cd20(&sub_1415b3660)) {
        Service *service = sub_1401983c0(&sub_1415b3660);
        service->table->set(service, 1);
    }
}
