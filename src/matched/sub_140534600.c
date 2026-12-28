typedef struct { double data[3]; } Value;
Value *sub_14071be80(int);
void sub_140534600(char *p, int id) {
    *(int *)(p + 0x8) = id;
    *(Value *)(p + 0x10) = *sub_14071be80(id);
}
