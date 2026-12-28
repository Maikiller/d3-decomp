struct E { ~E(); char p[0x18]; };
struct B {
    __declspec(code_seg(".x")) B();
    __declspec(code_seg(".x")) virtual ~B() {}
    char pad[0x470];
    E a[2];
    char q[0x558];
};
B::B() {}
