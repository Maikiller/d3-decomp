struct I1 { ~I1(); char p[0x80]; };
struct I2 { ~I2(); char c; };
struct W1 { I1 i; ~W1() {} };
struct W2 { I2 i; ~W2() {} };
struct G { W1 a; W2 b; };
G g_14146dbb0;
