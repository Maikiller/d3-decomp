extern short *sub_140120770(void *);
void f(void *a, void *b) {
    *(void **)(sub_140120770(a) + 8) = b;
}
