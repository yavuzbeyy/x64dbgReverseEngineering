#include <stdio.h>
#include <time.h>
#include <string.h>

// Coklu lisans kontrolu
typedef struct {
    int is_licensed;
    int days_remaining;
    char license_type[20];
} LicenseStatus;

// Hardware ID simulasyonu (basitlestirilmis)
unsigned int get_hardware_id() {
    return 0xDEADBEEF;  // Sabit hardware ID
}

// Lisans anahtarini dogrula
int validate_license_key(char* key, unsigned int hwid) {
    // Format: XXXX-YYYY-HWID_CHECKSUM
    if (strlen(key) != 19) return 0;
    if (key[4] != '-' || key[9] != '-' || key[14] != '-') return 0;

    // Basit checksum kontrolu
    unsigned int checksum = 0;
    for (int i = 0; i < 4; i++) {
        checksum += (key[i] - '0') * (i + 1);
    }

    // Hardware ID ile eslestir
    char hwid_str[10];
    sprintf(hwid_str, "%04X", (hwid & 0xFFFF));

    if (key[10] == hwid_str[0] && key[11] == hwid_str[1] &&
        key[12] == hwid_str[2] && key[13] == hwid_str[3]) {
        return 1;
    }

    return 0;
}

// Ana lisans kontrol fonksiyonu
LicenseStatus check_license_status() {
    LicenseStatus status;
    status.is_licensed = 0;
    status.days_remaining = 0;
    strcpy(status.license_type, "None");

    // 1. Lisans anahtari kontrolu
    FILE *fp = fopen("license.key", "r");
    if (fp != NULL) {
        char key[50];
        fgets(key, 50, fp);
        fclose(fp);

        // Satir sonu karakterini kaldir
        key[strcspn(key, "\n")] = 0;

        unsigned int hwid = get_hardware_id();
        if (validate_license_key(key, hwid)) {
            status.is_licensed = 1;
            strcpy(status.license_type, "Full");
            return status;
        }
    }

    // 2. Trial suresi kontrolu
    time_t install_date = 1704067200;  // 2024-01-01
    time_t current_time = time(NULL);
    int elapsed_days = (current_time - install_date) / (60 * 60 * 24);

    if (elapsed_days <= 30) {
        status.days_remaining = 30 - elapsed_days;
        strcpy(status.license_type, "Trial");
        return status;
    }

    // 3. Hicbiri gecerli degil
    strcpy(status.license_type, "Expired");
    return status;
}

void print_banner() {
    printf("==========================================\n");
    printf("   Ultimate Pro Software v3.0\n");
    printf("   Advanced License Protection System\n");
    printf("==========================================\n\n");
}

int main() {
    print_banner();

    LicenseStatus status = check_license_status();

    if (status.is_licensed) {
        printf("[+] FULL LICENSE ACTIVE\n");
        printf("[+] License Type: %s\n", status.license_type);
        printf("[+] All premium features unlocked!\n\n");

        printf(">>> Advanced Feature 1: ENABLED\n");
        printf(">>> Advanced Feature 2: ENABLED\n");
        printf(">>> Advanced Feature 3: ENABLED\n");
        printf(">>> Cloud Sync: ENABLED\n");
        printf(">>> Priority Support: ENABLED\n");

    } else if (strcmp(status.license_type, "Trial") == 0) {
        printf("[!] TRIAL MODE\n");
        printf("[!] Days Remaining: %d / 30\n", status.days_remaining);
        printf("[!] Limited functionality\n\n");

        printf(">>> Basic Feature 1: Enabled\n");
        printf(">>> Basic Feature 2: Enabled\n");
        printf(">>> Advanced Features: LOCKED\n");
        printf(">>> Cloud Sync: LOCKED\n");

    } else {
        printf("[-] ACCESS DENIED\n");
        printf("[-] License Status: %s\n", status.license_type);
        printf("[-] This software requires a valid license.\n\n");
        printf("[-] Options:\n");
        printf("[-]   1. Purchase a license\n");
        printf("[-]   2. Enter activation key\n");
        printf("[-]   3. Contact support\n");

        printf("\nPress Enter to exit...");
        getchar();
        return 1;
    }

    printf("\n==========================================\n");
    printf("Hardware ID: %08X\n", get_hardware_id());
    printf("==========================================\n");

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}
