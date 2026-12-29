struct N {
    char d[0x18];
    N *prev;
    N *next;
};
struct L {
    N *head;
    N *tail;
    void sub_1404a32e0(N *);
    N *sub_1404a2bc0(N *n);
};
N *L::sub_1404a2bc0(N *n)
{
    N *next = n->next;
    N *prev = n->prev;
    if (next) {
        if (prev) {
            next->prev = prev;
            n->prev->next = n->next;
        } else {
            next->prev = 0;
            head = n->next;
        }
    } else {
        if (prev) {
            prev->next = 0;
            tail = n->prev;
        } else {
            tail = 0;
            head = 0;
        }
    }
    sub_1404a32e0(n);
    return next;
}
