struct Service { void *reserved[2]; void (*release)(void *); };
extern struct Service *sub_140d961c0(char *);
void sub_140d94500(char *p) {
    if (*(void * *)(p + 0x38)) {
        struct Service *s = sub_140d961c0(p);
        if (s) s->release(*(void * *)(p + 0x38));
        *(void * *)(p + 0x38) = 0;
    }
}
