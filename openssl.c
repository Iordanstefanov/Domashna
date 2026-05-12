#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE* file = fopen("golqm_fail.txt", "w");
    if (!file) {
        printf("Greshka: Failyt ne moje da byde syzdaden!\n");
        return 1;
    }

    for (int i = 0; i < 1000; i++) {
        fputc('A', file);
    }

    fclose(file);
    printf("Failat s 1000 bayta e suzdaden uspeshno!\n");

    return 0;
}