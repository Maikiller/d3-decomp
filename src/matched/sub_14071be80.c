// sub_14071be80 (32 bytes) flags: /O2 /TP /GS-
struct T { char b[0x18]; }; extern T tab[]; int a();
T* sub_14071be80() { return &tab[a()]; }
