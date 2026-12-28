struct Service { void *reserved[2]; void (*release)(void *); };
extern struct Service *sub_140d88830(char *);
void sub_140d85f00(char *p) {
    if (*(void * *)(p + 0x38)) {
        struct Service *s = sub_140d88830(p);
        if (s) s->release(*(void * *)(p + 0x38));
        *(void * *)(p + 0x38) = 0;
    }
}
