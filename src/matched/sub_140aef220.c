extern "C" void *sub_140b179d0(void);
struct T { char pad[0x88]; char *o; bool f() { if (o != sub_140b179d0()) { if (*(int *)(o + 0x4c) == 3) return true; } return false; } };
extern "C" bool sub_140aef220(T *p) { return p && p->f(); }
