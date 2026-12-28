typedef struct Allocator Allocator;
struct Allocator { void *(*(*table))(Allocator *, int, int); };
extern void *sub_140bf8670(void *, void *);
void *sub_140be7e20(Allocator *p, void **arg)
{
    void *mem = p->table[4](p, 0x10c0, 8);
    if (!mem)
        return 0;
    return sub_140bf8670(mem, *arg);
}
