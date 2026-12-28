typedef struct Service Service;
typedef struct {
    void *reserved;
    void (*set)(Service *, int, int);
} Methods;
struct Service { Methods *methods; };
extern Service *sub_14166ef50;
extern char sub_1415bfc60;
extern void *sub_140197f80(void *);
extern void sub_140514d10(void *, int, int);

void sub_1402d5b20(void)
{
    if (sub_14166ef50) {
        sub_14166ef50->methods->set(sub_14166ef50, 1, 0);
        sub_140514d10(sub_140197f80(&sub_1415bfc60), 1, 0);
    }
}
