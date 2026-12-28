struct Value { char data[0x38]; Value();  };
extern "C" void sub_1404b9190(Value *);
inline Value::Value() { sub_1404b9190(this); }
struct Result { __int64 data[4]; Result(Value *, void *); ~Result(); };
extern "C" void sub_1404b3bd0(Result *, Value *, void *);
inline Result::Result(Value *v, void *arg) { sub_1404b3bd0(this, v, arg); }
extern "C" Result sub_1404b47f0(int, int, void *arg) {
    Value v;
    return Result(&v, arg);
}
