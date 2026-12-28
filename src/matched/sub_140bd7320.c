typedef struct { void **owner; void *data; int used; unsigned capacity; } Buffer;
extern "C" void sub_140b86860(Buffer *, unsigned);

extern "C" void sub_140bd7320(Buffer *p, unsigned n) {
    if (!n) {
        void **owner = p->owner;
        (*(void (***)(void **, void *))owner)[7](owner, p->data);
        p->data = 0;
        p->capacity = 0;
    } else {
        n = n < 8 ? 8 : n;
        if (n < p->capacity)
            sub_140b86860(p, n);
    }
}
