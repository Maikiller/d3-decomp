struct Obj {
    char d[0x10];
    Obj() { sub(); }
    void sub();
    ~Obj();
};
struct sub_140c14610 { char d[0x10]; sub_140c14610(); ~sub_140c14610(); };
extern "C" int sub_140c021d0(void *, unsigned, char *, int, void *);
extern "C" int sub_140c10680(void *, void *, void *, int);
extern "C" int sub_140c10490(void *, void *);
extern "C" int sub_140c022f0(void *, unsigned, int, char *, void *, int *);
extern "C" void sub_140c16020(void *, void *);
extern "C" int sub_140c101d0(void *, void *, int, unsigned, void *);
extern "C" const char *sub_140be2690(int);
extern "C" void sub_140c1ad60(const char *, int, const char *, int, const char *, ...);
extern "C" const char g_14117fd98[], g_140fc6ead[], g_14117daf8[];
struct Entry { int size; int pad; char obj[8]; };
struct Table { char head[0x8]; void *file; unsigned count; char pad[4]; Entry entries[1]; };
extern "C" int sub_140c014d0(char *self, unsigned id, char *src, int *out, void *extra, int flag)
{
    sub_140c14610 obj;
    char buf[0x30c];
    int err = sub_140c021d0(*(void **)(self + 0x8), id, buf, 0x30c, &obj);
    if (!err) {
        if (flag)
            err = sub_140c10680(src, &obj, extra, flag);
        else
            err = sub_140c10490(src, &obj);
        if (!err) {
            Entry *entry = &((Table *)self)->entries[id];
            err = sub_140c022f0(*(void **)(self + 0x8), id, entry->size, buf, &obj, out);
            if (!err) {
                entry->size = *out;
                sub_140c16020(entry->obj, &obj);
                err = sub_140c101d0(src, entry->obj, *(int *)(self + 0x10), id, *(void **)(src + 0x40));
                if (err)
                    sub_140c1ad60(g_14117daf8, 4, g_140fc6ead, 0, g_14117fd98, id, err, sub_140be2690(err));
            }
        }
    }
    return err;
}
