extern "C" void sub_14017db80(void *);
extern int sub_140345010(void *);
extern void *sub_140525ed0(void *);
extern int sub_14051e5c0(void *, void *);
struct Str { char d[0x20]; __forceinline ~Str() { sub_14017db80(this); } };
struct Base { char pad[0x28]; Str a; __forceinline ~Base() {} }; struct Info { Base base; __int64 x; Str b; Str c; };
extern Info sub_140525cd0(void *, int);
extern void sub_1405e3040(void *, Info *);
static __forceinline int busy(char *self)
{
    void *p = *(void **)(*(char **)(self + 0x8) + 0x130);
    return p && sub_140345010(p) ? 1 : 0;
}
static __forceinline int lookup(char *self, void *id)
{
    void *owner = *(void **)(*(char **)(self + 0x8) + 0x8);
    return sub_14051e5c0(owner, sub_140525ed0(id));
}
int sub_1405e8560(char *self, void *out)
{
    int flag = busy(self);
    if (*(int *)(self + 0x460) == 2) {
        void *id = self + 0x458;
        if (!flag || lookup(self, id)) {
            Info info = sub_140525cd0(id, -1);
            sub_1405e3040(out, &info);
            return 1;
        }
    }
    return 0;
}
