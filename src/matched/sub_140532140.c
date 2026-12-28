extern unsigned char sub_1405daaf0(void *, int *, void *, void *);
extern void sub_14051e900(void *, int, void *, void *);

void sub_140532140(char *p, int id, char *obj, void *arg) {
    if (!sub_1405daaf0(p + 0x10, &id, obj + 0xa0, obj + 0xb0))
        sub_14051e900(p + 0x110, id, obj, arg);
}
