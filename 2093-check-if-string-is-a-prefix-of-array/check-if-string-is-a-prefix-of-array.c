bool isPrefixString(char* s, char** words, int wordsSize) {
    for (int i = 0, len; *s && i < wordsSize; i++) {

        len = strlen(words[i]);

        if (strncmp(s, words[i], len) != 0) {
            return false;
        }
        else {
            s += len;
        }
    }
    return (*s == 0);
}