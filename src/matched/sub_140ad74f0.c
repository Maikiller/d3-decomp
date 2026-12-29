struct Result { void *p; Result(); Result(const Result &); ~Result(); };
struct Obj {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual Result get();
    Result sub_140ad74f0();
};
Result Obj::sub_140ad74f0() { return get(); }
