typedef unsigned __int64 U;
typedef struct Alloc Alloc;

struct Alloc { char *vt; };
void *sub_140b92b20(void *, void *, int);
void sub_140b92ad0(void *, int);
void sub_140bb57c0(char *p, unsigned count)
{
    U size;
    Alloc *a = *(Alloc **)p;
    void *mem = (*(void *(**)(Alloc *, U *, U, int))((char *)a->vt + 0x18))(a, &size, (U)count << 5, 8);
    void *data = sub_140b92b20(mem, *(void **)(p + 8), *(int *)(p + 0x10));
    sub_140b92ad0(*(void **)(p + 0x8), *(int *)(p + 0x10));
    a = *(Alloc **)p;
    (*(void (**)(Alloc *, void *))((char *)a->vt + 0x38))(a, *(void **)(p + 0x8));
    *(void **)(p + 0x8) = data;
    *(unsigned *)(p + 0x14) = (unsigned)(size >> 5);
}
