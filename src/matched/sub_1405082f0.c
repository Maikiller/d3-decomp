int sub_140507270(void *, void *);
int sub_140507ac0(void *, int, void *);
int sub_1405082f0(void *obj, void *key) {
    int index = sub_140507270(obj, key);
    if (index == -1) return 0;
    return sub_140507ac0(obj, index, key);
}
