struct Object;
struct Table { void *slots[9]; void (*run)(struct Object *,int); };
struct Object { struct Table *table; long long fields[2]; unsigned char flags; };
extern char g_141521dd0[];
extern int g_1413ef258;
extern struct Object *sub_1401983c0(void *);
void sub_140294010(void) {
    if ((sub_1401983c0(g_141521dd0)->flags & 4) && g_1413ef258) {
        struct Object *obj = sub_1401983c0(g_141521dd0);
        obj->table->run(obj,0);
    }
}
