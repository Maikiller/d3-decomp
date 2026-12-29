void sub_14017b820(char *, char *, char *);
struct Pair {
    char *first, *second; Pair(const Pair &v) {
        sub_14017b820((char *)this, v.first, v.second);
    } ~Pair();
};
struct sub_14091bdb0 {
    int tag;
    Pair value;
    sub_14091bdb0(int, Pair *);
};
sub_14091bdb0::sub_14091bdb0(int n, Pair *v) : tag(n), value(*v) {
}
