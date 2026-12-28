typedef unsigned __int64 Size;
struct Alloc;
struct Table {
    void *reserved[3];
    void *(*alloc)(struct Alloc *,Size *,Size,int);
    void *more[3];
    void (*release)(struct Alloc *,void *);
};
struct Alloc { struct Table *table; };
struct Vector { struct Alloc *allocator; void *data; unsigned size, capacity; };
extern void *sub_140c07bb0(void *,void *,unsigned);
extern void sub_140c07b60(void *,unsigned);
void sub_140c09710(struct Vector *self,unsigned n) {
    Size bytes;
    struct Alloc *a = self->allocator;
    void *(*allocate)(struct Alloc *,Size *,Size,int) = a->table->alloc;
    void *data = allocate(a,&bytes,(Size)n * 0x18,8);
    data = sub_140c07bb0(data,self->data,self->size);
    sub_140c07b60(self->data,self->size);
    self->allocator->table->release(self->allocator,self->data);
    self->data = data;
    self->capacity = (unsigned)(bytes / 0x18);
}
