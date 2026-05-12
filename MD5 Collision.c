#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

void calculate_and_print_hash(const char* filename, const EVP_MD* md_algo, const char* algo_name) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Failyt ne moje da se otvori %s\n", filename);
        return;
    }

    EVP_MD_CTX* mdctx = EVP_MD_CTX_new();
    EVP_DigestInit_ex(mdctx, md_algo, NULL);

    unsigned char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        EVP_DigestUpdate(mdctx, buffer, bytes_read);
    }

    unsigned char md_value[EVP_MAX_MD_SIZE];
    unsigned int md_len;
    EVP_DigestFinal_ex(mdctx, md_value, &md_len);

    EVP_MD_CTX_free(mdctx);
    fclose(file);

    printf("%-8s | %s : ", algo_name, filename);
    for (unsigned int i = 0; i < md_len; i++) {
        printf("%02x", md_value[i]);
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        return 1;
    }

    calculate_and_print_hash(argv[1], EVP_md5(), "MD5");
    calculate_and_print_hash(argv[2], EVP_md5(), "MD5");

    printf("\n");

    calculate_and_print_hash(argv[1], EVP_sha256(), "SHA-256");
    calculate_and_print_hash(argv[2], EVP_sha256(), "SHA-256");

    return 0;
}