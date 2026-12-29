extern "C" void sub_14095a2d0(void *);
extern "C" void sub_14056ae80(void *);
struct Callback {
    void *table;
    char data[0x10];
    ~Callback() { (*(void (**)(void *, int, int))table)(data, 0, 0); }
};
struct First { char data[0x18]; ~First() { sub_14056ae80(this); } };
struct Second { ~Second() { sub_14095a2d0(this); } };
struct Object { void *head; Callback callback; First first; Second second; };
void sub_140e02f00(Object *p) { p->~Object(); }
