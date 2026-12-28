extern "C" void sub_140963290(void *);
struct Obj { virtual void destroy(int); int refs; __forceinline void release() { if (--refs == 0) destroy(1); } };
struct Ref { Obj *p; __forceinline ~Ref() { if (p) p->release(); } };
struct Handler {
    void (**ops)(void *, int, int);
    char storage[0x20 - 0x10];
    __forceinline ~Handler() { (*ops)((char *)this + 0x8, 0, 0); }
};
struct Mid { char data[0x58 - 0x20]; __forceinline ~Mid() { sub_140963290(this); } };
struct Owner { void *head; Handler h; Mid m; Ref r; ~Owner(); };
Owner::~Owner() {}
void sub_140e02c60(Owner *p) { p->~Owner(); }
