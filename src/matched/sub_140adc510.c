struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_141162f80[];
inline sub_140ad10f0 &operator<<(sub_140ad10f0 &log, const char *message) {
    return log.sub_140ad1360(message);
}
struct Node {
    Node *parent, *left, *right;
    int key;
    void ***items;
};
void *sub_140adc510(Node *root, int key, int index) {
    Node *it = root;
    for (Node *n = root->parent; n;) {
        if (n->key >= key) {
            it = n;
            n = n->left;
        } else n = n->right;
    }
    if (it == root || key < it->key) it = root;
    it == root ?
        LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_141162f80, 0x13c)
            .sub_140ad1360("CHECK failed: iter != extensions_.end(): ")
            << "Index out-of-bounds (field is empty).") : (void)0;
    return (*it->items)[index];
}
