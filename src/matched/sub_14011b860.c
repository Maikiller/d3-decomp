struct Item { void *ptr; Item(); ~Item(); };
extern int sub_14011b810(void *, void *);
int f(void *a) {
    Item local;
    return sub_14011b810(&local, a);
}
