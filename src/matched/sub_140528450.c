extern "C" void sub_140175be0(void *);
struct Node { Node *next; };
struct TableBase {
    unsigned __int64 count; Node **data;
    ~TableBase() {
        if (data) {
            for (unsigned __int64 i = 0; i < count; ++i) {
                Node *n = data[i];
                while (n) { Node *x = n->next; sub_140175be0(n); n = x; }
            }
            sub_140175be0(data);
            data = 0;
        }
    }
};
struct Table : TableBase { ~Table() {} };
struct C { __int64 q; Table t; ~C(); };
C::~C() {}
