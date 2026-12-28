typedef struct { void *reserved; void **ptr; int valid; } Handle;
extern void *sub_14152db90;

int sub_1402cddc0(Handle *obj)
{
    return obj->valid && *obj->ptr == sub_14152db90;
}
