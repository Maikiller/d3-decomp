extern void sub_140b74e20(void *);
extern void sub_140c15900(void *);

struct Entry {
    char *item;
    bool acquired;
    ~Entry();
};
Entry::~Entry() {
    if (acquired) {
        char *item = this->item;
        sub_140b74e20(item);
        item = item[9] ? 0 : item;
        if (item) sub_140c15900(item);
    }
}
