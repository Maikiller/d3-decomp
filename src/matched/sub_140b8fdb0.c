typedef unsigned __int64 Value;
struct Vector { void *allocator; Value *data; unsigned size, capacity; };
extern void sub_140b91900(struct Vector *,unsigned);
Value *sub_140b8fdb0(struct Vector *p,const Value *v) {
    if (p->size == (p->capacity & 0x7fffffff)) sub_140b91900(p,p->size + 1);
    Value *slot = p->data + p->size;
    *slot = *v;
    ++p->size;
    return slot;
}
