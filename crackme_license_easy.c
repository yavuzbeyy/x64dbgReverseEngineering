#include <stdio.h>
#include <time.h>

int check_license() {
    // Lisans bitis tarihi: 2024-12-31
    time_t expiry_date = 1735689600;  // Unix timestamp
    time_t current_time = time(NULL);

    if (current_time > expiry_date) {
        return 0;  // Lisans suresi dolmus
    }
    return 1;  // Lisans gecerli
}

int main() {
    printf("======================================\n");
    printf("   Professional Software v1.0\n");
    printf("======================================\n\n");

    if (check_license()) {
        printf("[+] License Valid\n");
        printf("[+] Welcome to Professional Software!\n");
        printf("[+] All features are available.\n\n");
        printf(">>> Running premium features...\n");
        printf(">>> Feature 1: Activated\n");
        printf(">>> Feature 2: Activated\n");
        printf(">>> Feature 3: Activated\n");
    } else {
        printf("[-] LICENSE EXPIRED!\n");
        printf("[-] Your trial period has ended.\n");
        printf("[-] Please purchase a license to continue.\n");
        printf("[-] Contact: sales@example.com\n");
    }

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}
