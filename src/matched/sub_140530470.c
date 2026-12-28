extern "C" { void sub_14019cd20x(); int sub_14019cd20(void *); struct Object; typedef int (*Fn)(Object *, int); struct Vtable { char e[0x80]; Fn volatile invoke; }; struct Object { Vtable *table; };
Object *sub_140197d90(void *); void *sub_140197f00(void *); void sub_1405304e0(void); void sub_14050af80(void *, void (*)(void), int, int, void *, void *); }
struct Target { void sub_14050af80(void (*)(void), int, int, void *, void *); };
extern "C" void sub_140530470(void *p) { if (sub_14019cd20(p)) { Object *o = sub_140197d90(p); if (o->table->invoke(o, 0xd)) { void *t = sub_140197f00(p); void *z = 0; ((Target*)t)->sub_14050af80(sub_1405304e0, 0, 0, z, z); } } }
