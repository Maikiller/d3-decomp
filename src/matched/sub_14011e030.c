struct Temp { void *ptr; Temp(void *); ~Temp(); };
extern void * sub_14011afd0(void *);
extern void sub_14011f2b0(void *, void *);
void f(void **a, void *b) {
    Temp obj(sub_14011afd0(b));
    sub_14011f2b0(obj.ptr, *a);
    sub_14011f2b0(a, obj.ptr);
}
