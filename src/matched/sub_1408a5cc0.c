void sub_1408a5c50(volatile int *);
void sub_1408a5d10(volatile int *);
void sub_140120390(void *);
void sub_1408a5cc0(volatile int *state) {
    if (*state) {
        if (*state == 2) sub_1408a5c50(state);
        *state = 3;
        sub_1408a5d10(state);
        sub_140120390((char *)state + 0x20);
        *state = 0;
    }
}
