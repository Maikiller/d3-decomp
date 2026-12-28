extern int sub_1401c4ca0(void *);
extern int g_141707b10;
extern void ***(*g_140fc18f0)(int);
extern void *sub_1401c47b0(void *, int);
extern int sub_140737850(void *);

int sub_14034cc70(void *p) {
    int id = sub_1401c4ca0(p);
    if (id != 0xffffffff) {
        void *owner = *(void **)((char *)**g_140fc18f0(g_141707b10) + 0x198);
        if (owner) {
            void *item = sub_1401c47b0(*(void **)owner, id);
            if (item) {
                if (!sub_140737850(item))
                    return 0;
                return 1;
            }
        }
    }
    return 0;
}
