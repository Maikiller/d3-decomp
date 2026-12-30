struct Registry;
struct Table { void *f0, *f1; char *(*find)(Registry *, int); };
struct Registry { Table *table; };
extern "C" Registry *sub_140917e40(void);
bool sub_140905910(int id) {
    Registry *r = sub_140917e40();
    char *(*find)(Registry *, int) = r->table->find;
    char *entry = find(r, id);
    return entry && *(int *)(entry + 0xc) == 1;
}
