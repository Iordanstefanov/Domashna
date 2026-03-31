#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_SIZE 1024

char* encrypt_text(const char* text, const char* key) {
    int text_len = strlen(text);
    int key_len = strlen(key);
    char* result = (char*)malloc(text_len + 1);
    if (result == NULL) {
        return NULL;
    }
    int key_idx = 0;
    for (int i = 0; i < text_len; i++) {
        char current = text[i];
        if (isalpha(current)) {
            int shift = toupper(key[key_idx % key_len]) - 'A';
            if (islower(current)) {
                result[i] = 'a' + (current - 'a' + shift) % 26;
            }
            else {
                result[i] = 'A' + (current - 'A' + shift) % 26;
            }
            key_idx++;
        }
        else {
            result[i] = current;
        }
    }
    result[text_len] = '\0'; 
    return result;
}
char* decrypt_text(const char* code, const char* key) {
    int code_len = strlen(code);
    int key_len = strlen(key);
    char* result = (char*)malloc(code_len + 1);
    if (result == NULL) {
        return NULL;
    }
    int key_idx = 0;
    for (int i = 0; i < code_len; i++) {
        char current = code[i];
        if (isalpha(current)) {
            int shift = toupper(key[key_idx % key_len]) - 'A';
            if (islower(current)) {
                result[i] = 'a' + (current - 'a' - shift + 26) % 26;
            }
            else {
                result[i] = 'A' + (current - 'A' - shift + 26) % 26;
            }
            key_idx++;
        }
        else {
            result[i] = current;
        }
    }
    result[code_len] = '\0';
    return result;
}
int main() {
    char input_text[MAX_SIZE];
    char secret_key[MAX_SIZE];
    printf("Vyvedi tekst:");
    fgets(input_text, MAX_SIZE, stdin);
    input_text[strcspn(input_text, "\n")] = 0;
    printf("Vyvedi klyuch: ");
    scanf("%s", secret_key);
    char* encrypted = encrypt_text(input_text, secret_key);
    printf("Kriptirano: %s\n", encrypted);
    char* decrypted = decrypt_text(encrypted, secret_key);
    printf("Dekriptirano: %s\n", decrypted);
    free(encrypted);
    free(decrypted);

    return 0;
}