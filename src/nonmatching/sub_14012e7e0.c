extern void sub_140175470(void *, __int64);
extern void sub_14012c1f0(void *, void *, void *);
struct Item {
    void **head;
    ~Item();
};
Item::~Item() {
    sub_14012c1f0(this, this, head[1]);
    sub_140175470(head, 128);
}
