extern "C" void *sub_140b7b690(void *, void *, void *, bool *);
extern "C" bool sub_140b9d1d0(void *p, void *end, void *key) { bool found = false; void *v = sub_140b7b690(p, end, key, &found); return !found && v == end ? true : false; }
