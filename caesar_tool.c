#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc != 5) {
        printf("Greshka v broq na argumentite!\n");
        printf("Trqbva da e: ./caesar_tool -e input.txt key.txt output.txt\n");
        return 1;
    }
    char* opcia = argv[1];
    char* vhod = argv[2];
    char* klyuch = argv[3];
    char* izhod = argv[4];
    if (strcmp(opcia, "-e") != 0 && strcmp(opcia, "-d") != 0) {
        printf("Greshka! Izpolzvai -e za kriptirane ili -d za dekriptiraneto.\n");
        return 1;
    }
    FILE* fKlyuch = fopen(klyuch, "r");
    if (fKlyuch == NULL) {
        printf("Ne moje da se otvori faila s klyucha\n");
        return 1;
    }
    int shift;
    fscanf(fKlyuch, "%d", &shift); 
    fclose(fKlyuch);
    if (strcmp(opcia, "-d") == 0) {
        shift = -shift;
    }
    shift = shift % 26;
    if (shift < 0) {
        shift = shift + 26;
    }
    FILE* fVhod = fopen(vhod, "r");
    FILE* fIzhod = fopen(izhod, "w");
    if (fVhod == NULL || fIzhod == NULL) {
        printf("Problem s otvarqneto na tekstovite failove\n");
        return 1;
    }
    int simvol;
    while ((simvol = fgetc(fVhod)) != EOF) {
        if (simvol >= 'a' && simvol <= 'z') {
            simvol = 'a' + (simvol - 'a' + shift) % 26;
        }
        else if (simvol >= 'A' && simvol <= 'Z') {
            simvol = 'A' + (simvol - 'A' + shift) % 26;
        }
        fputc(simvol, fIzhod);
    }
    fclose(fVhod);
    fclose(fIzhod);
    printf("Failyt e uspeshno obraboten!\n");
    return 0;
}