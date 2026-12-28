// flags: /O2 /GS- /TP /EHa
extern "C" {
struct S{ char c; S():c(0){} }; S* sub_140153ed0(void*){ return new S; }
}
