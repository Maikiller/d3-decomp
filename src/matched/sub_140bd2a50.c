typedef struct { void **owner; void *data; int size, capacity; } Buffer;
extern void sub_140b86020(Buffer *), sub_140ba92a0(Buffer *, int);
extern void *sub_140b7b7c0(void *, void *, int);

Buffer *sub_140bd2a50(Buffer *p, Buffer *src) {
    void **owner = p->owner;
    if (owner == src->owner) {
        ((void (**)(void **, void *))*owner)[7](owner, p->data);
        p->data = src->data;
        p->size = src->size;
        p->capacity = src->capacity;
        src->data = 0;
        src->size = src->capacity = 0;
    } else {
        sub_140b86020(p);
        sub_140ba92a0(p, src->size);
        p->data = sub_140b7b7c0(p->data, src->data, src->size);
        p->size = src->size;
        sub_140b86020(src);
    }
    return p;
}
