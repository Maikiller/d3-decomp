extern "C" {
extern int sub_140134650(void *);
extern unsigned g_141707b10;
extern char ***(*g_140fc18f0)(unsigned);
extern void *sub_1401c47b0(void *, int);
extern void sub_1401db370(void *, int);

void *sub_1401da270(char *p) {
    if (sub_140134650(p) != 0x5)
        return (void *)0;
    unsigned id = *(unsigned *)(p + 0x34);
    if (id != 0xffffffff) {
        char ***handle = g_140fc18f0(g_141707b10);
        char *root = **handle;
        void **manager = *(void ***)(root + 0x198);
        if (manager) {
            void *result = sub_1401c47b0(*manager, id);
            if (result)
                return result;
        }
    }
    sub_1401db370(p, 0);
    return 0;
}
}
