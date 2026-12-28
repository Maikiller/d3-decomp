struct Node {
    void *reserved;
    void (*destroy)(void *);
    __int64 refs;
};
extern int sub_140120230(__int64 *);
extern void sub_140175470(void *);

struct Handle {
    void *other;
    Node *ptr;
    ~Handle();
};

Handle::~Handle()
{
    if (ptr) {
        if (!sub_140120230(&ptr->refs)) {
            Node *node = ptr;
            node->destroy(node + 1);
            sub_140175470(node);
        }
        ptr = 0;
    }
}
