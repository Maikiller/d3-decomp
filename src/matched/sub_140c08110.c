typedef void (*Release)(void *, void *);
struct Owner { Release *table; };
struct List { struct Owner *owner; void *data; int count, capacity; };
void sub_140c07b60(void *, int);
void sub_140c081b0(struct List *);
void sub_140c08c60(struct List *, int);
void *sub_140c07bb0(void *, void *, int);
struct List *sub_140c08110(struct List *p, struct List *src) {
    if (p->owner == src->owner) {
        sub_140c07b60(p->data, p->count);
        p->owner->table[7](p->owner, p->data);
        p->data = src->data;
        p->count = src->count;
        p->capacity = src->capacity;
        src->data = 0;
        src->count = src->capacity = 0;
    } else {
        sub_140c081b0(p);
        sub_140c08c60(p, src->count);
        p->data = sub_140c07bb0(p->data, src->data, src->count);
        p->count = src->count;
        sub_140c081b0(src);
    }
    return p;
}
