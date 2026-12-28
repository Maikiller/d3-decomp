extern void sub_140175470(void *, __int64);
extern void sub_14012c090(void *, void *, void *);
struct Item {
    void **head;
    ~Item();
};
Item::~Item() {
    sub_14012c090(this, this, head[1]);
    sub_140175470(head, 136);
}
