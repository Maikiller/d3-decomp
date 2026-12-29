typedef struct Obj Obj;
struct Obj {
    struct Methods {
        void (*a[3])(void);
        int (*open)(Obj *,void *,void *,void *);
        void (*b[3])(void);
        void (*close)(Obj *);
    } *methods;
};
int sub_140c1b0d0(Obj *p, void *target, void *arg, void *size, void *data)
{
    if (!target) return p->methods->open(p,arg,size,data);
    if (!size) p->methods->close(p);
    return 0;
}
