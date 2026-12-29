extern "C" void *sub_1401bf7c0(void *, int);
extern "C" char g_141162f80[];
extern "C" char g_1411630b0[];
extern "C" char g_1411630e0[];
struct LogMessage {
    char d[0x40];
    LogMessage(int level, const char *file, int line);
    ~LogMessage();
    LogMessage &operator<<(const char *s);
};
struct LogFinisher { void operator=(LogMessage &m); };
struct Node { Node *head; Node *left; Node *right; int key; int pad; void *value; };
struct Iter {
    Node *p;
    Iter(Node *n) : p(n) {}
    bool operator!=(const Iter &o) const { return p != o.p; }
    Node *operator->() const { return p; }
};
struct Ext {
    Node *root;
    Node *header() const { return (Node *)this; }
    Iter end() const { return Iter(header()); }
    Iter find(const int &key) const {
        Node *y = header();
        Node *x = root;
        while (x) {
            if (!(x->key < key)) { y = x; x = x->left; }
            else x = x->right;
        }
        if (y == header() || key < y->key) return end(); return Iter(y);
    }
    void *get(int key, int index) const {
        Iter it = find(key);
        !(!(it != end())) ? (void)0 : LogFinisher() = LogMessage(3, g_141162f80, 0x1ef) << g_1411630b0 << g_1411630e0;
        return sub_1401bf7c0(it->value, index);
    }
};
extern "C" void *sub_140add8a0(Ext *m, int key, int index) { return m->get(key, index); }
