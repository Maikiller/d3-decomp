void *sub_1401ba3b0(void);
void sub_1402a8d10(void *);
extern void *g_1416c5f08;
void sub_14048bf90(void) {
    sub_1402a8d10(sub_1401ba3b0());
    if (g_1416c5f08) {
        char *obj = *(void * *)((char *)g_1416c5f08 + 0x8);
        if (obj) {
            void (*callback)(void *) = *(void (**)(void *))obj;
            if (callback) callback(obj + 0x18);
        }
    }
}
