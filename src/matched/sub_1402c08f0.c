extern "C" void sub_14017cec0(void *,void *);
struct Field { char data[0x28]; Field(void *src) { sub_14017cec0(this, src); } ~Field(); };
struct Value { void *header; Field field; void *tail; Value(void **v, void *src) : field(src), tail(*v) {} }; struct R { void *ptr; Value value; R(void *p, void **v, void *src) : ptr(p), value(v, src) {} ~R(); };
R sub_1402c08f0(void *p, void **v, void *src) { return R(p, v, src); }
