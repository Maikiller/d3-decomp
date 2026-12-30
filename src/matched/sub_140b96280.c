typedef struct { char bytes[16]; } Block;
typedef void (*Callback)(void *, Block *);
void sub_140b96280(char *p, Block *src) {
    Block copy = *src;
    (*(Callback *)(p + 0x8))(*(void **)(p + 0x10), &copy);
}
