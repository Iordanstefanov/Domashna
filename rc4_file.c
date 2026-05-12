#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rc4_crypt(unsigned char* key, int keylen, unsigned char* data, int datalen, unsigned char* output) {
    unsigned char S[256];
    int i, j = 0;
    unsigned char temp;
    for (i = 0; i < 256; i++) {
        S[i] = i;
    }
    for (i = 0; i < 256; i++) {
        j = (j + S[i] + key[i % keylen]) % 256;
        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }
    i = 0;
    j = 0;
    for (int k = 0; k < datalen; k++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;
        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
        unsigned char keystreamByte = S[(S[i] + S[j]) % 256];
        output[k] = data[k] ^ keystreamByte;
    }
}
int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Greshka! Izpolzvai: ./rc4_file input.png output.enc mypassword\n");
        return 1;
    }
    char* vhoden_fail = argv[1];
    char* izhoden_fail = argv[2];
    char* parola = argv[3];
    FILE* fIn = fopen(vhoden_fail, "rb");
    if (fIn == NULL) {
        printf("Problem pri otvarqne na faila za chetene!\n");
        return 1;
    }
    fseek(fIn, 0, SEEK_END);
    long razmer = ftell(fIn);
    fseek(fIn, 0, SEEK_SET);
    unsigned char* vhodni_danni = (unsigned char*)malloc(razmer);
    unsigned char* izhodni_danni = (unsigned char*)malloc(razmer);
    if (vhodni_danni == NULL || izhodni_danni == NULL) {
        printf("Nqma pamet!\n");
        fclose(fIn);
        return 1;
    }
    fread(vhodni_danni, 1, razmer, fIn);
    fclose(fIn);
    int daljina_parola = strlen(parola);
    rc4_crypt((unsigned char*)parola, daljina_parola, vhodni_danni, razmer, izhodni_danni);
    FILE* fOut = fopen(izhoden_fail, "wb");
    if (fOut == NULL) {
        printf("Problem pri suzdavaneto na noviq fail!\n");
        free(vhodni_danni);
        free(izhodni_danni);
        return 1;
    }
    fwrite(izhodni_danni, 1, razmer, fOut);
    fclose(fOut);
    free(vhodni_danni);
    free(izhodni_danni);
    printf("Gotovo! Failyt e obraboten!\n");
    return 0;
}