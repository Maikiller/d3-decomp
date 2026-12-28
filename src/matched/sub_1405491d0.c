typedef struct Service Service;
typedef struct {
    void *slots[32];
    void (*set)(Service *, int);
} Methods;
struct Service { Methods *methods; };
typedef struct { void *reserved[4]; Service *service; } Context;
extern Context *sub_14036fb10(void);
extern void sub_140548f60(void *);

void sub_1405491d0(void *obj)
{
    Service *service = sub_14036fb10()->service;
    service->methods->set(service, 1);
    sub_140548f60(obj);
}
