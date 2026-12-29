struct sub_140c158e0 { void *data; sub_140c158e0(); ~sub_140c158e0(); };
struct sub_140c15f40 { void *data; sub_140c15f40(); ~sub_140c15f40(); };
struct Object : sub_140c158e0 {
    sub_140c15f40 first, second;
    int state;
    Object() : state(0) {}
};
inline void *operator new(size_t, void *p) { return p; }
Object *sub_140f42a80(void *p) { return new(p) Object; }
