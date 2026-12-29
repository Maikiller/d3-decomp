struct Entry { char data[0x94]; };
struct Table { void *owner; void *state; Entry items[1]; };
extern "C" void *sub_14017da10(Entry *);
struct Handle { Table *table; ~Handle() { table = 0; } };
extern "C" void *sub_14087d3c0(int i, Handle handle)
{
    return i == -1 ? 0 : sub_14017da10(handle.table->items+i);
}
