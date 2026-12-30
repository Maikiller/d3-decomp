typedef struct {int a,b,c;} Entry;
int sub_1403c8510(int, int, int);
void sub_1403c9d80(char *p) {
    if (*(void **)(p + 0x10)) {
        int index = *(int *)(p + 0x20);
        *(int *)(p + 0x20) = index + 1;
        Entry *item = (Entry *)*(void **)(p + 0x8) + ((__int64)index + 1);
        *(int *)(p + 0x3c) = sub_1403c8510(*(int *)(p + 0x0), item->a, item->c);
    }
}
