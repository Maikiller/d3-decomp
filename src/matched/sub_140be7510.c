typedef struct Allocator Allocator;
struct Allocator { void *(*(*table))(Allocator *, int, int); };
extern void *sub_140be7650(void *, void *);
void *sub_140be7510(Allocator *p, void **arg)
{
    void *mem = p->table[4](p, 0xec8, 8);
    if (!mem)
        return 0;
    return sub_140be7650(mem, *arg);
}
