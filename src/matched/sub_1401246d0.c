extern void (*query)(int *);
int f(void) {
    int data[12] = {0};
    query(data);
    return data[8] ? data[8] : 1;
}
