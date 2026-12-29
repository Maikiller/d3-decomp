extern "C" {
extern char g_1411747f0[], g_141174570[];
void **sub_140b84e00(void *);
void **sub_14017dce0(void *);
void sub_140b78120(void *);
void sub_140175470(void *, unsigned __int64);
}
struct List {
    char storage[0x18];
    ~List() { sub_140b78120(this); }
};
struct Base {
    void *table;
    void *owner;
    List a, b, c;
    ~Base() { table = g_141174570; }
};
struct Object : Base {
    char reserved[8];
    List d, e;
    ~Object() {
        table = g_1411747f0;
        void **end = sub_140b84e00(&e);
        for (void **it = sub_14017dce0(&e); it != end; ++it)
            (*(void (**)(void *, void *))((char *)*(void **)owner + 0x38))(owner, *it);
    }
};
extern "C" void *sub_140b9df20(Object *obj, unsigned flags)
{
    obj->~Object();
    if (flags & 1) sub_140175470(obj, 0xd0);
    return obj;
}
