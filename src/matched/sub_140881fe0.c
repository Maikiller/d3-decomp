float *sub_1406ece70(int);
float sub_140881fe0(int index) {
    float *value;
    if (index >= 1 && (value = sub_1406ece70(index)))
        return *value;
    return 1.0f;
}
