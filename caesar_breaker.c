#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Greshka!"\n");
        return 1;
    }
    char* secretText = argv[1];
    int length = strlen(secretText);
    printf("Тestvame vsichki vuzmozhni klyuchove\n");
    for (int k = 1; k <= 25; k++) {
        printf("Otmestvane %2d: ", k);
        for (int i = 0; i < length; i++) {
            char current_char = secretText[i];
            if (current_char >= 'A' && current_char <= 'Z') {
                current_char = current_char - k;
                if (current_char < 'A') {
                    current_char = current_char + 26;
                }
            }
            else if (current_char >= 'a' && current_char <= 'z') {
                current_char = current_char - k;
                if (current_char < 'a') {
                    current_char = current_char + 26;
                }
            }
            printf("%c", current_char);
        }
        printf("\n");
    }
    return 0;
}