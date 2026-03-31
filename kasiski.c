#include <stdio.h>
#include <string.h>

int nameri_nod(int a, int b) {
    while (b!= 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}
int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Greshka! Izpolzvay: ./kasiski\n");
        return 1;
    }
    char* text = argv[1];
    int len = strlen(text);
    int distances[1000];
    int dist_count = 0;
    printf("Skanirane za povtarqshti se bukvi\n");
    for (int i = 0; i < len - 2; i++) {
        for (int j = i + 1; j < len - 2; j++) {
            if (strncmp(text + i, text + j, 3) == 0) {
                int dist = j - i;
                char bukvi[4];
                strncpy(bukvi, text + i, 3);
                bukvi[3] = '\0';
                printf("Found \"%s\": Pos %d & Pos %d -> Distance: %d\n", bukvi, i, j, dist);
                if (dist_count < 1000) {
                    distances[dist_count] = dist;
                    dist_count++;
                }
            }
        }
    }
    if (dist_count == 0) {
        printf("Nqma namereni povtoreniq.\n");
        return 0;
    }

    int obsht_nod = distances[0];
    for (int i = 1; i < dist_count; i++) {
        obsht_nod = nameri_nod(obsht_nod, distances[i]);
    }
    printf("---Analiz na Kasiski---\n");
    printf("Namereni sa obshto %d povtoreniq.\n", dist_count);
    printf("Nai-golemiqt obsht delitel na vsichki distancii e: %d\n", obsht_nod);
    printf("Dyljinata na klyucha nai-veroqtno e: %d!\n", obsht_nod);

    return 0;
}
