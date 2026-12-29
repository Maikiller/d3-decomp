extern void *sub_14092a510(void *, int);
extern void *sub_14092a620(void *, int);

void *sub_14092a440(void *p, int id) {
    void *result = sub_14092a510(p, id);
    if (result)
        return result;
    result = sub_14092a620(p, id);
    if (!result)
        result = p;
    return result;
}
