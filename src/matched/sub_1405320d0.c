extern unsigned char sub_1405daaf0(void *, int *, void *, void *);
extern void sub_14051e900(void *, int, void *, void *);

void sub_1405320d0(char *p, int id, char *obj, void *arg) {
    if (!sub_1405daaf0(p + 0x10, &id, obj + 0x38, obj + 0x48))
        sub_14051e900(p + 0x48, id, obj, arg);
}
