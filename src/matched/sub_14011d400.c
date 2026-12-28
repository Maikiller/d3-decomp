struct Item { void *a, *b; };
void * f(void) {
    return new Item();
}
