struct Pair { int first, second; };
int sub_1407347b0(int, Pair *);
int sub_140734270(int, void *);
static __forceinline bool find(int key, int &value) {
    Pair pair;
    if (sub_1407347b0(key, &pair)) { value = pair.second; return true; }
    return false;
}
int sub_140734230(char *p, void *out) {
    int id;
    if (find(*(int *)(p + 4), id)) return sub_140734270(id, out);
    return 0;
}
