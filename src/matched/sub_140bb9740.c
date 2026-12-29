typedef void (*Release)(void *, void *);
struct Owner { Release *table; };
struct List { struct Owner *owner; void *data; int count, capacity; };
void sub_140bb7000(void *, int);
void sub_140bb9a20(struct List *);
void sub_140bba700(struct List *, int);
void *sub_140bb70b0(void *, void *, int);
struct List *sub_140bb9740(struct List *p, struct List *src) {
    if (p->owner == src->owner) {
        sub_140bb7000(p->data, p->count);
        p->owner->table[7](p->owner, p->data);
        p->data = src->data;
        p->count = src->count;
        p->capacity = src->capacity;
        src->data = 0;
        src->count = src->capacity = 0;
    } else {
        sub_140bb9a20(p);
        sub_140bba700(p, src->count);
        p->data = sub_140bb70b0(p->data, src->data, src->count);
        p->count = src->count;
        sub_140bb9a20(src);
    }
    return p;
}
