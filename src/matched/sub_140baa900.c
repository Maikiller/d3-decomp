struct Entry { char data[0xc0]; };
struct Array { void *ctx; struct Entry *data; unsigned count, capacity; };
extern void sub_140bad720(struct Array *, unsigned);
extern void sub_140bab4f0(struct Entry *);
void sub_140baa900(struct Array *p) {
    if (p->count == p->capacity) sub_140bad720(p, p->count + 1);
    sub_140bab4f0(&p->data[p->count]);
    ++p->count;
}
