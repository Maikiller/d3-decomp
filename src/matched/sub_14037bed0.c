void sub_14018e6b0(int*, int*), sub_140190e40(void*);
typedef void (*Fn)(void*);
void sub_14037bed0(Fn **p) {
    struct {
        unsigned a, b;
        int x, y;
    } v;
    v.a = v.b = 0;
    sub_14018e6b0(&v.x, &v.y);
    sub_140190e40(&v);
    (**p)(p);
}
