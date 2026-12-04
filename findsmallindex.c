
int firstMatchingIndex(char* s) {
    int n = 0;

    while (s[n] != '\0') {
        n++;
    }

    for (int i = 0; i < n; i++) {
        if (s[i] == s[n - i - 1]) {
            return i;
        }
    }

    return -1;
}
