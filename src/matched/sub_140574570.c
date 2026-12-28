void sub_1404a1490(void* p);
void sub_14056d4a0(void* p, int b, void* c);
struct H {
    void* p; bool dirty;
    void* get() { if (dirty) { dirty = false; sub_1404a1490(p); } return p; }
};
extern "C" void sub_140574570(char* o, void* unused, int b, void* c)
{
    sub_14056d4a0(((H*)(o + 0x60))->get(), b, c);
}
