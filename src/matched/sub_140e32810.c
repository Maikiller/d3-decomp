struct Message {
    virtual ~Message();
    virtual void clear() = 0;
    virtual void reset() = 0;
    virtual bool valid() = 0;
};
extern void sub_140e385d0(void *, Message **);

bool sub_140e32810(char *p, Message *msg) {
    if (msg && msg->valid()) sub_140e385d0(p + 0x38, &msg);
    return true;
}
