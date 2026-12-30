struct Zero { void *p; ~Zero() { p = 0; } };
struct Member {
    Zero a;
    void *x;
    Zero b;
    void sub_140193d20();
    ~Member() { sub_140193d20(); }
};
struct Owner {
    Zero head;
    void *pad;
    Member member;
    ~Owner() {}
};
void sub_140193610(Owner *p) { p->~Owner(); }
