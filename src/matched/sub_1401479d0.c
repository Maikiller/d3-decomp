struct sub_140147700 { char x; ~sub_140147700(); };
struct A { virtual ~A() {} void *pad; sub_140147700 m; };
struct B : A { virtual ~B() {} };
struct sub_1401479d0 : B { virtual ~sub_1401479d0(); };
sub_1401479d0::~sub_1401479d0() {}
