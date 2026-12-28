extern int (*g_140fc1fd8)(__int64, unsigned, int *);
unsigned char sub_14092c660(__int64 socket) {
    int mode = 0;
    return g_140fc1fd8(socket, 0x8004667e, &mode) == 0;
}
