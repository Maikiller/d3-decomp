typedef unsigned char (*Get)(char *, int, char * *);
int sub_14091b8f0(char * p, int id, char * value, char * *out) {
    char * obj = *(char * *)(p + 0x8);
    if (!(*(Get *)(*(char * *)obj + 0x20))(obj, id, &value)) return 1;
    *out = value;
    return 0;
}
