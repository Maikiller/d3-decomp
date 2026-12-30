struct Point { int x, y, z; Point(int a, int b, int c) : x(a), y(b), z(c) {} };
struct Result { __int64 data[2]; };
void sub_140a9cb30(Result *, char *, char *, Point);
void sub_140a9d010(char *p, int x, int y, int z) {
    Result result;
    sub_140a9cb30(&result, p + 0x8, p + 0x208, Point(x, y, z));
}
