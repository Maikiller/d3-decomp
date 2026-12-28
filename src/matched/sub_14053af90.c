struct Obj;
struct Table { void *slots[29]; void (*run)(struct Obj *,void *,void *); };
struct Obj { struct Table *table; };
extern struct Obj *sub_1401983c0(void *);
void sub_14053af90(char *p) {
    struct Obj *obj = sub_1401983c0(p + 0xb0);
    obj->table->run(obj,p + 0x2c0,p + 0x2c8);
}
