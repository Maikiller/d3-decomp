typedef unsigned __int64 U;
typedef struct Alloc Alloc;

struct Alloc { char *vt; };
void *sub_140b8d0a0(void *, void *, int);
void sub_140b77c60(void *, int);
void sub_140b8d770(char *p, unsigned count)
{
    U size;
    Alloc *a = *(Alloc **)p;
    void *mem = (*(void *(**)(Alloc *, U *, U, int))((char *)a->vt + 0x18))(a, &size, (U)count << 7, 8);
    void *data = sub_140b8d0a0(mem, *(void **)(p + 8), *(int *)(p + 0x10));
    sub_140b77c60(*(void **)(p + 0x8), *(int *)(p + 0x10));
    a = *(Alloc **)p;
    (*(void (**)(Alloc *, void *))((char *)a->vt + 0x38))(a, *(void **)(p + 0x8));
    *(void **)(p + 0x8) = data;
    *(unsigned *)(p + 0x14) = (unsigned)(size >> 7);
}
