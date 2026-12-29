extern unsigned char sub_140b82690(char *);
extern char *sub_140b9dff0(char *);
extern void sub_140c07450(char *);
void sub_140c07870(char *p) {
    char *field = p + 0x8;
    if (sub_140b82690(field) || *(unsigned *)(sub_140b9dff0(field) + 0x4) > 0u)
        sub_140c07450(field);
}
