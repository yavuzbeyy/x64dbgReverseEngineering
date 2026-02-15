#include <stdio.h>
#include <time.h>
#include <string.h>

// Lisans dosyasini kontrol et
int check_license_file() {
    FILE *fp = fopen("license.dat", "r");
    if (fp == NULL) {
        return 0;  // Lisans dosyasi bulunamadi
    }

    char license_key[50];
    fgets(license_key, 50, fp);
    fclose(fp);

    // Basit bir lisans key kontrolu
    if (strncmp(license_key, "PROD-", 5) == 0) {
        return 1;
    }
    return 0;
}

int check_trial_days() {
    // Program ilk calistirma tarihi: 2024-01-01
    time_t install_date = 1704067200;  // Unix timestamp
    time_t current_time = time(NULL);

    // 30 gunluk trial suresi
    int trial_days = 30;
    int elapsed_days = (current_time - install_date) / (60 * 60 * 24);

    if (elapsed_days > trial_days) {
        return 0;  // Trial suresi dolmus
    }
    return trial_days - elapsed_days;  // Kalan gun sayisi
}

int main() {
    printf("==========================================\n");
    printf("   Enterprise Edition v2.5\n");
    printf("==========================================\n\n");

    // Once lisans dosyasini kontrol et
    if (check_license_file()) {
        printf("[+] Full License Detected\n");
        printf("[+] Welcome, Premium User!\n");
        printf("[+] Unlimited access granted.\n");
    } else {
        // Lisans yoksa trial kontrolu yap
        int remaining_days = check_trial_days();

        if (remaining_days > 0) {
            printf("[!] Trial Mode\n");
            printf("[!] Days remaining: %d\n", remaining_days);
            printf("[!] Limited features available.\n\n");
            printf(">>> Basic features activated.\n");
        } else {
            printf("[-] TRIAL EXPIRED!\n");
            printf("[-] Your 30-day trial has ended.\n");
            printf("[-] Please purchase a license.\n");
            printf("[-] Visit: www.example.com/buy\n");
            printf("\nPress Enter to exit...");
            getchar();
            return 1;
        }
    }

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}
