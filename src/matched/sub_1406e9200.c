struct S { char d[0x30]; S(); ~S(); };
extern "C" void sub_14095a280(void *);
extern "C" void sub_14095a2d0(void *);
extern "C" void sub_1408fd3a0(void *, void *);
extern "C" void sub_1406e91b0(void *, void *);
struct O { char d[0x30]; O() { sub_14095a280(this); } ~O() { sub_14095a2d0(this); } };
extern "C" void sub_1406e9200(void *a, void *b) {
    O o;
    sub_1408fd3a0(b, &o);
    sub_1406e91b0(a, &o);
}
