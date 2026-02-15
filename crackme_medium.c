#include <stdio.h>
#include <string.h>

// XOR ile sifrelenmi password kontrolu
int check_password(char* input) {
    char encrypted[] = {0x32, 0x24, 0x37, 0x26, 0x33, 0x5a, 0x00}; // "Hacker" XOR 0x42
    char decrypted[20];
    int i;

    for (i = 0; i < strlen(encrypted); i++) {
        decrypted[i] = encrypted[i] ^ 0x42;
    }
    decrypted[i] = '\0';

    return strcmp(input, decrypted) == 0;
}

int main() {
    char password[50];

    printf("=================================\n");
    printf("   CRACKME - Medium Level\n");
    printf("=================================\n");
    printf("Enter password: ");

    scanf("%49s", password);

    if (check_password(password)) {
        printf("\n[+] Access Granted!\n");
        printf("[+] Excellent! You cracked it.\n");
    } else {
        printf("\n[-] Access Denied!\n");
        printf("[-] Invalid password.\n");
    }

    printf("\nPress Enter to exit...");
    getchar();
    getchar();

    return 0;
}
