struct Object {
    char data[0x20];
    Object(int);
    static void *operator new(unsigned __int64) throw();
    static void operator delete(void *);
};
extern "C" void *sub_140175460(unsigned __int64);
inline void *Object::operator new(unsigned __int64 size) throw() { return sub_140175460(size); }
Object *sub_14012b010(void *ctx, __int64 value) {
    return new Object((int)value);
}
