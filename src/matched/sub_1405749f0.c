void sub_1404a1490(void* p);
void sub_14056da40(void* p, void* b);
struct H {
    void* p; bool dirty;
    void* get() { if (dirty) { dirty = false; sub_1404a1490(p); } return p; }
};
extern "C" void sub_1405749f0(char* o, void* b)
{
    sub_14056da40(((H*)(o + 0x60))->get(), b);
}
