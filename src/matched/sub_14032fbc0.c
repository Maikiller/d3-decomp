void *operator new(unsigned __int64) noexcept;
struct Node {
    void *ptr;
    Node() : ptr(0) {}
};
extern Node *g_14166f060;
extern "C" void sub_14032fbc0()
{
    g_14166f060 = new Node;
}
