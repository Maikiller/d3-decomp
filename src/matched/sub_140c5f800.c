unsigned char sub_140c5f800(const unsigned char* s){ if(s){ while(*s){ if(*s++ & 0x80) return 0; } } return 1; }
