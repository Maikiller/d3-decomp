extern void* vftable[];
void op_delete(void*, unsigned __int64);
void* f(void* self, unsigned flags)
{
    *(void**)self = vftable;
    if (flags & 1) op_delete(self, 0x1270);
    return self;
}
