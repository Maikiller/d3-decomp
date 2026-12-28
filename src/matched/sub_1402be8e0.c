typedef struct Service Service;
typedef struct {
    void *slots[32];
    void (*set)(Service *, int);
} Methods;
struct Service { Methods *methods; };
typedef struct { void *reserved[4]; Service *service; } Context;
extern Context *sub_14036fb10(void);
extern void sub_1402bddf0(void *);

void sub_1402be8e0(void *obj)
{
    Service *service = sub_14036fb10()->service;
    service->methods->set(service, 1);
    sub_1402bddf0(obj);
}
