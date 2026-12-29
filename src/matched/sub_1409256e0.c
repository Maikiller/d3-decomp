struct Result { ~Result(); };
struct Provider {
    virtual void first() = 0;
    virtual void second() = 0;
    virtual Result get(int) = 0;
};
struct Owner {
    Provider *provider;
    Result sub_1409256e0();
};
Result Owner::sub_1409256e0()
{
    return provider->get(1);
}
