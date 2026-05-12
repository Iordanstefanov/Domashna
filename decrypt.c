#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>

void encrypt(unsigned char* text, int text_len, unsigned char* key, unsigned char* iv, unsigned char* cipher, int* cipher_len) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    int len;
    *cipher_len = 0;

    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);
    EVP_EncryptUpdate(ctx, cipher, &len, text, text_len);
    *cipher_len += len;
    EVP_EncryptFinal_ex(ctx, cipher + len, &len);
    *cipher_len += len;

    EVP_CIPHER_CTX_free(ctx);
}

int decrypt(unsigned char* cipher, int cipher_len, unsigned char* key, unsigned char* iv, unsigned char* text, int* text_len) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    int len;
    *text_len = 0;

    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);

    EVP_DecryptUpdate(ctx, text, &len, cipher, cipher_len);
    *text_len += len;

    if (EVP_DecryptFinal_ex(ctx, text + len, &len) <= 0) {
        printf("Greshen klyuch!\n");
        EVP_CIPHER_CTX_free(ctx);
        return 0; 
    }
    *text_len += len;

    EVP_CIPHER_CTX_free(ctx);
    return 1; 
}

int main() {
    unsigned char key[32] = "TainaParola123456789012345678901";
    unsigned char iv[16] = "TovaEIV123456789";

    unsigned char text[] = "Tova e test";
    int text_len = strlen((char*)text);

    unsigned char cipher[1024];
    int cipher_len;

    unsigned char decrypted[1024];
    int decrypted_len;

    printf("1. Originalen tekst: %s\n", text);

    encrypt(text, text_len, key, iv, cipher, &cipher_len);
    printf("2. Tekstat e kriptiran uspeshno.\n");

    if (decrypt(cipher, cipher_len, key, iv, decrypted, &decrypted_len)) {
        decrypted[decrypted_len] = '\0';
        printf("3. Dekriptiran tekst: %s\n", decrypted);
    }

    return 0;
}