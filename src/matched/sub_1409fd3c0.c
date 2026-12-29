typedef void (*Action)(void *, const void *, int);
extern "C" Action g_140fce128;
struct Value {
    void *type;
    Action *method;
    char data[0x10];
    Value(const Value &src) { Action f = *src.method; f(data, src.data, 1); type = src.type; method = src.method; }
    ~Value() { (*method)(data, 0, 0); }
    void reset() { Action f = *method; f(data, 0, 0); }
    void take(Value &src) {
        Action f = *src.method;
        f(data, src.data, 2);
        type = src.type;
        method = src.method;
        *(void *volatile *)&src.type = 0;
        *(Action *volatile *)&src.method = &g_140fce128;
    }
    void assign(const Value &src) {
        if (this != &src) {
            Value tmp(src);
            reset();
            take(tmp);
        }
    }
};
extern "C" void sub_1409fd3c0(char *p, Value *src)
{
    ((Value *)(p + 0x208))->assign(*src);
}
