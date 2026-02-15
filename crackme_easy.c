#include <stdio.h>
#include <string.h>

int main() {
    char password[50];

    printf("=================================\n");
    printf("   CRACKME - Easy Level\n");
    printf("=================================\n");
    printf("Enter password: ");

    scanf("%49s", password);

    // Basit string karsilastirma
    if (strcmp(password, "Secret123") == 0) {
        printf("\n[+] Access Granted!\n");
        printf("[+] Congratulations! You found the password.\n");
    } else {
        printf("\n[-] Access Denied!\n");
        printf("[-] Wrong password. Try again.\n");
    }

    printf("\nPress Enter to exit...");
    getchar();
    getchar();

    return 0;
}
