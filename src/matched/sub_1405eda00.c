extern const char* tbl_1413f8060[12];
int strcmp(const char*, const char*);
#pragma intrinsic(strcmp)
int sub_1405eda00(void* a, const char* s){ unsigned int i; if(s){ for(i=0;i<12;i++) if(strcmp(s,tbl_1413f8060[i])==0) return 1; } return 0; }
