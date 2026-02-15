#include <stdio.h>
#include <string.h>

// Serial key dogrulama algoritmasi
int validate_serial(char* serial) {
    int checksum = 0;
    int i;

    // Serial format: XXXX-YYYY-ZZZZ (15 karakter)
    if (strlen(serial) != 14) return 0;
    if (serial[4] != '-' || serial[9] != '-') return 0;

    // Ilk blogun toplami
    for (i = 0; i < 4; i++) {
        if (serial[i] < '0' || serial[i] > '9') return 0;
        checksum += (serial[i] - '0');
    }

    // Checksum kontrolu
    if (checksum != 18) return 0;

    // Ikinci blok: ilk blogun tersi
    for (i = 0; i < 4; i++) {
        if (serial[5 + i] != serial[3 - i]) return 0;
    }

    // Ucuncu blok: belirli bir deger olmali
    if (serial[10] != '2' || serial[11] != '0' ||
        serial[12] != '2' || serial[13] != '6') return 0;

    return 1;
}

int main() {
    char serial[50];

    printf("=================================\n");
    printf("   CRACKME - Hard Level\n");
    printf("=================================\n");
    printf("Enter serial key (XXXX-YYYY-ZZZZ): ");

    scanf("%49s", serial);

    if (validate_serial(serial)) {
        printf("\n[+] Serial Key Valid!\n");
        printf("[+] Registration successful.\n");
        printf("[+] Welcome, master hacker!\n");
    } else {
        printf("\n[-] Invalid Serial Key!\n");
        printf("[-] Please purchase a valid license.\n");
    }

    printf("\nPress Enter to exit...");
    getchar();
    getchar();

    return 0;
}
