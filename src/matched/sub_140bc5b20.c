extern "C" void *sub_140c1fb50(void *, void *, void *, bool *);
extern "C" bool sub_140bc5b20(void *p, void *end, void *key) { bool found = false; void *v = sub_140c1fb50(p, end, key, &found); return !found && v == end ? true : false; }
