#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>

void sleep_us(int microseconds) {
    Sleep(microseconds / 50);
}
#else
#include <unistd.h>
void sleep_us(int microseconds) {
    usleep(microseconds);
}
#endif

typedef struct {
    char name[50];
    char ram[10];
    char storage[30];
    char chip[30];
    int year;
    int battery;
    long long new_price;
    long long second_price;
} iPhone;

typedef struct {
    char transaction_id[20];
    char date[20];
    char time[20];
    char customer_name[100];
    char phone[20];
    char email[100];
    char address[200];
    char payment_method[50];
    char transaction_type[10];
    char phone_model[50];
    char condition[10];
    long long price;
} Transaction;

iPhone hp_list[100];
int hp_count = 0;

void main_menu();
void menuBuy();
void menuSell();
void tampilkanDaftarHP();
void beliHP();
void tambahHP();
void quickSort();
void sortByYear(int ascending);
void sortByBattery(int ascending);
void sortByNewPrice(int ascending);
void sortBySecondPrice(int ascending);
void sortByRAM(int ascending);
void loadData(char *filename);
void saveData(char *filename);
void clearScreen();
void formatRupiah(long long value, char *result);
void inputCustomerData(Transaction *trans);
void saveTransaction(Transaction trans);
void generateTransactionID(char *id);
int extractRAMValue(char *ram);
void cariHP();
void doyourhellajob();
void toLowerCase(char *str);
void lihatTransaksi();
void printHeader(const char *title);
void printDivider();
int validateYear(const char *label, int *value);
int validateRAM(int *value);
int validateStorage(int *value);
int validateChipModel(char *string);
int validateAddress(char *address);
int validatePositiveInt(const char *prompt, int *value);
int validatePositiveLongLong(const char *prompt, long long *value);
int validateString(const char *prompt, char *buffer, int max_len);
int validateEmail(const char *email);
int validatePhone(const char *phone);
void clearInputBuffer();
void printlogo(const char *str, int delayt);

int main() {
    clearScreen();
    char *filename = "daftarhp.txt";
    printf("\n");
    const char *art =
	"\n"
	"                               AAAAAA            \n"
	"                             AAAAAAAA            \n"
	"                           AAAAAAAAAA            \n"
	"                          AAAAAAAAAA             \n"
	"                         AAAAAAAAAA              \n"
	"                        AAAAAAAAAA               \n"
	"                        AAAAAAAA                 \n"
	"                        AAAAA                    \n"
	"         AAAAAAAAAAAA       AAAAAAAAAAAAAAA      \n"
	"      AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA    \n"
	"    AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA  \n"
	"   AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA \n"
	"  AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA   \n"
	" AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA     \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA      \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA       \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA        \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA        \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA       \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA       \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA      \n"
	"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA     \n"
	" AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA    \n"
	" AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA \n"
	"  AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\n"
	"  AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\n"
	"   AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA \n"
	"    AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA  \n"
	"     AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA   \n"
	"       AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA    \n"
	"        AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA     \n"
	"         AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA       \n"
	"            AAAAAAAAAA       AAAAAAAAAAA         \n"
	"\n"
	"\n"
	"Smart iStore: Sistem Informasi Manajemen Penjualan dan Inventaris iPhone"
	"\n"
	"press to continue..";

    // Cetak dengan efek typing (delay 5000 microdetik = 5ms per char → cukup cepat)
    printlogo(art, 500);
    printf("\n");
    getchar();

    loadData(filename);
    main_menu();
    return 0;
}

void clearScreen() { 
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void printHeader(const char *title) {
    int len = strlen(title);
    int total_width = 50;
    int padding = (total_width - len - 2) / 2;
    
    printf("\n");
    for (int i = 0; i < total_width; i++) printf("=");
    printf("\n");
    for (int i = 0; i < padding; i++) printf(" ");
    printf(" %s ", title);
    for (int i = 0; i < padding; i++) printf(" ");
    printf("\n");
    for (int i = 0; i < total_width; i++) printf("=");
    printf("\n");
}

void printDivider() {
    for (int i = 0; i < 50; i++) printf("-");
    printf("\n");
}

void formatRupiah(long long value, char *result) {
    char temp[50];
    sprintf(temp, "%lld", value);
    
    int len = strlen(temp);
    int comma_count = (len - 1) / 3;
    int result_len = len + comma_count;
    
    result[0] = 'R';
    result[1] = 'p';
    int j = 2;
    int count = 0;
    
    for (int i = 0; i < len; i++) {
        if (i > 0 && (len - i) % 3 == 0) {
            result[j++] = '.';
        }
        result[j++] = temp[i];
    }
    result[j] = '\0';
}

int validateRAM(int *value) {
    char input[50];
    int attempts = 0;
    
    while (attempts < 3) {
        printf("RAM (angka 1-999): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("[!] Error reading input!\n");
            attempts++;
            continue;
        }
        
        input[strcspn(input, "\n")] = 0;
        
        if (strlen(input) == 0) {
            printf("[!] Input tidak boleh kosong!\n");
            attempts++;
            continue;
        }
    
        int valid = 1;
        for (int i = 0; input[i] != '\0'; i++) {
            if (!isdigit(input[i])) {
                valid = 0;
                break;
            }
        }
        
        if (!valid) {
            printf("[!] Hanya boleh angka!\n");
            attempts++;
            continue;
        }
        
        *value = atoi(input);
        
        if (*value <= 0 || *value > 999) {
            printf("[!] RAM harus antara 1-999!\n");
            attempts++;
            continue;
        }
        
        return 1;
    }
    
    printf("[!] Terlalu banyak percobaan!\n");
    return 0;
}

int validateYear(const char *label, int *value) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int currentYear = t->tm_year + 1900;
    int attempts = 0;

    while (attempts < 3){
    printf("%s", label);
    scanf("%d", value);
    if (*value < 1000) {
        printf("[!] Tahun minimal 1000!\n");
        attempts++;
         continue;
    }

    if (*value > currentYear) {
        printf("[!] Tahun tidak boleh melebihi tahun sekarang (%d)!\n", currentYear);
        attempts++;
        continue;
    }
    getchar();
    return 1;
   }
  printf("[!] Terlalu banyak percobaan!\n");
 return 0;
}

int validateStorage(int *value) {
    char input[50];
    int attempts = 0;
    
    while (attempts < 3) {
        printf("Storage (angka 1-9999): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("[!] Error reading input!\n");
            attempts++;
            continue;
        }
        
        input[strcspn(input, "\n")] = 0;
        
        if (strlen(input) == 0) {
            printf("[!] Input tidak boleh kosong!\n");
            attempts++;
            continue;
        }
        
        int valid = 1;
        for (int i = 0; input[i] != '\0'; i++) {
            if (!isdigit(input[i])) {
                valid = 0;
                break;
            }
        }
        
        if (!valid) {
            printf("[!] Hanya boleh angka!\n");
            attempts++;
            continue;
        }
        
        *value = atoi(input);
        
        if (*value <= 0 || *value > 9999) {
            printf("[!] Storage harus antara 1-9999!\n");
            attempts++;
            continue;
        }
        
        return 1;
    }
    
    printf("[!] Terlalu banyak percobaan!\n");
    return 0;
}

int validateChipModel(char *string) {
    if (strlen(string) == 0) {
        printf("[!] tidak boleh kosong!\n");
        return 0;
    }
    
    int has_letter = 0;
    int only_digits = 1;
    
    for (int i = 0; string[i] != '\0'; i++) {
        if (isalpha(string[i])) {
            has_letter = 1;
            only_digits = 0;
        }
        if (!isdigit(string[i]) && !isspace(string[i])) {
            only_digits = 0;
        }
    }
    
    if (!has_letter || only_digits) {
        printf("[!] harus berisi huruf, tidak boleh angka saja!\n");
        return 0;
    }
    
    return 1;
}

int validateAddress(char *address) {
    if (strlen(address) == 0) {
        printf("[!] Alamat tidak boleh kosong!\n");
        return 0;
    }
    
    int has_letter = 0;
    
    for (int i = 0; address[i] != '\0'; i++) {
        if (isalpha(address[i])) {
            has_letter = 1;
            break;
        }
    }
    
    if (!has_letter) {
        printf("[!] Alamat harus berisi huruf, tidak boleh angka saja!\n");
        return 0;
    }
    
    return 1;
}

int validatePositiveInt(const char *prompt, int *value) {
    char input[50];
    int attempts = 0;
    
    while (attempts < 3) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("[!] Error reading input!\n");
            attempts++;
            continue;
        }
        
        input[strcspn(input, "\n")] = 0;
        
        if (strlen(input) == 0) {
            printf("[!] Input tidak boleh kosong!\n");
            attempts++;
            continue;
        }
        
        int valid = 1;
        for (int i = 0; input[i] != '\0'; i++) {
            if (!isdigit(input[i])) {
                valid = 0;
                break;
            }
        }
        
        if (!valid) {
            printf("[!] Hanya boleh angka!\n");
            attempts++;
            continue;
        }
        
        *value = atoi(input);
        
        if (*value <= 0) {
            printf("[!] Nilai harus positif!\n");
            attempts++;
            continue;
        }
        
        return 1;
    }
    
    printf("[!] Terlalu banyak percobaan!\n");
    return 0;
}

int validatePositiveLongLong(const char *prompt, long long *value) {
    char input[50];
    int attempts = 0;
    
    while (attempts < 3) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("[!] Error reading input!\n");
            attempts++;
            continue;
        }
        
        input[strcspn(input, "\n")] = 0;
        
        if (strlen(input) == 0) {
            printf("[!] Input tidak boleh kosong!\n");
            attempts++;
            continue;
        }
        
        int valid = 1;
        for (int i = 0; input[i] != '\0'; i++) {
            if (!isdigit(input[i])) {
                valid = 0;
                break;
            }
        }
        
        if (!valid) {
            printf("[!] Hanya boleh angka!\n");
            attempts++;
            continue;
        }
        
        *value = atoll(input);
        
        if (*value <= 0) {
            printf("[!] Nilai harus positif!\n");
            attempts++;
            continue;
        }

        if (*value < 1 || *value > 50000000){
            printf("[!] Tidak boleh di bawah 1 dan 50.000.000!\n");
            attempts++;
            continue;
        }
        return 1;
    }
    
    printf("[!] Terlalu banyak percobaan!\n");
    return 0;
}

void printlogo(const char *str, int delay_us) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) {
        putchar(str[i]);
        fflush(stdout);   // Flush agar langsung muncul di layar
        usleep(delay_us); // Delay dalam *microsecond* (10000 = 10 ms)
    }
}


int validateString(const char *prompt, char *buffer, int max_len) {
    printf("%s", prompt);
    if (fgets(buffer, max_len, stdin) == NULL) {
        return 0;
    }
    
    buffer[strcspn(buffer, "\n")] = 0;
    
    if (strlen(buffer) == 0) {
        printf("[!] Input tidak boleh kosong!\n");
        return 0;
    }
    
    return 1;
}

int validateEmail(const char *email) {
    int at_count = 0;
    int dot_count = 0;
    
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') at_count++;
        if (email[i] == '.') dot_count++;
    }
    
    return (at_count == 1 && dot_count >= 1 && strlen(email) >= 5);
}

int validatePhone(const char *phone) {
    if (strlen(phone) < 10 || strlen(phone) > 15) {
        return 0;
    }
    
    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit(phone[i]) && phone[i] != '+' && phone[i] != '-') {
            return 0;
        }
    }
    
    return 1;
}

void generateTransactionID(char *id) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(id, "TRX%04d%02d%02d%02d%02d%02d",
            tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, 
            tm.tm_hour, tm.tm_min, tm.tm_sec);
}

int extractRAMValue(char *ram) {
    int value = 0;
    sscanf(ram, "%d", &value);
    return value;
}

void inputCustomerData(Transaction *trans) {
    printf("\n");
    printHeader("DATA CUSTOMER");
    
    while (!validateString("Nama Lengkap: ", trans->customer_name, sizeof(trans->customer_name))) {
        printf("[!] Mohon masukkan nama yang valid!\n");
    }
 
    int phone_valid = 0;
    while (!phone_valid) {
        printf("Nomor Telepon: ");
        scanf("%s", trans->phone);
        clearInputBuffer();
        
        if (validatePhone(trans->phone)) {
            phone_valid = 1;
        } else {
            printf("[!] Nomor telepon tidak valid! (10-15 digit)\n");
        }
    }
    
    int email_valid = 0;
    while (!email_valid) {
        printf("Email: ");
        scanf("%s", trans->email);
        clearInputBuffer();
        
        if (validateEmail(trans->email)) {
            email_valid = 1;
        } else {
            printf("[!] Format email tidak valid!\n");
        }
    }
    
    int address_valid = 0;
    while (!address_valid) {
        printf("Alamat Lengkap: ");
        scanf(" %[^\n]", trans->address);
        clearInputBuffer();
        
        if (validateAddress(trans->address)) {
            address_valid = 1;
        }
    }
    
    printf("\n");
    printHeader("METODE PEMBAYARAN");
    printf("1. Transfer Bank\n");
    printf("2. E-Wallet (GoPay/OVO/Dana)\n");
    printf("3. Kartu Kredit/Debit\n");
    printf("4. Cash/Tunai\n");
    printDivider();
    
    int payment_choice;
    int valid_choice = 0;
    
    while (!valid_choice) {
        printf("Pilih metode pembayaran (1-4): ");
        if (scanf("%d", &payment_choice) != 1) {
            printf("[!] Input tidak valid!\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        switch(payment_choice) {
            case 1:
                strcpy(trans->payment_method, "Transfer Bank");
                valid_choice = 1;
                break;
            case 2:
                strcpy(trans->payment_method, "E-Wallet");
                valid_choice = 1;
                break;
            case 3:
                strcpy(trans->payment_method, "Kartu Kredit/Debit");
                valid_choice = 1;
                break;
            case 4:
                strcpy(trans->payment_method, "Cash/Tunai");
                valid_choice = 1;
                break;
            default:
                printf("[!] Pilihan tidak valid! Masukkan 1-4.\n");
        }
    }
    
    generateTransactionID(trans->transaction_id);
    
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(trans->date, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
    sprintf(trans->time, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
}

void saveTransaction(Transaction trans) {
    FILE *file = fopen("transaksi.txt", "a");
    if (file == NULL) {
        file = fopen("transaksi.txt", "w");
        fprintf(file, "TRANSACTION_ID,DATE,TIME,CUSTOMER_NAME,PHONE,EMAIL,ADDRESS,PAYMENT_METHOD,TYPE,PHONE_MODEL,CONDITION,PRICE\n");
        fclose(file);
        file = fopen("transaksi.txt", "a");
    }
    
    fprintf(file, "%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%lld\n",
            trans.transaction_id,
            trans.date,
            trans.time,
            trans.customer_name,
            trans.phone,
            trans.email,
            trans.address,
            trans.payment_method,
            trans.transaction_type,
            trans.phone_model,
            trans.condition,
            trans.price);
    
    fclose(file);
}

void sortByYear(int ascending) {
    for (int i = 0; i < hp_count - 1; i++) {
        for (int j = 0; j < hp_count - i - 1; j++) {
            int swap = ascending ? (hp_list[j].year > hp_list[j + 1].year) : (hp_list[j].year < hp_list[j + 1].year);
            if (swap) {
                iPhone temp = hp_list[j];
                hp_list[j] = hp_list[j + 1];
                hp_list[j + 1] = temp;
            }
        }
    }
}

void sortByBattery(int ascending) {
    for (int i = 0; i < hp_count - 1; i++) {
        for (int j = 0; j < hp_count - i - 1; j++) {
            int swap = ascending ? (hp_list[j].battery > hp_list[j + 1].battery) : (hp_list[j].battery < hp_list[j + 1].battery);
            if (swap) {
                iPhone temp = hp_list[j];
                hp_list[j] = hp_list[j + 1];
                hp_list[j + 1] = temp;
            }
        }
    }
}

void sortByNewPrice(int ascending) {
    for (int i = 0; i < hp_count - 1; i++) {
        for (int j = 0; j < hp_count - i - 1; j++) {
            int swap = ascending ? (hp_list[j].new_price > hp_list[j + 1].new_price) : (hp_list[j].new_price < hp_list[j + 1].new_price);
            if (swap) {
                iPhone temp = hp_list[j];
                hp_list[j] = hp_list[j + 1];
                hp_list[j + 1] = temp;
            }
        }
    }
}

void sortBySecondPrice(int ascending) {
    for (int i = 0; i < hp_count - 1; i++) {
        for (int j = 0; j < hp_count - i - 1; j++) {
            int swap = ascending ? (hp_list[j].second_price > hp_list[j + 1].second_price) : (hp_list[j].second_price < hp_list[j + 1].second_price);
            if (swap) {
                iPhone temp = hp_list[j];
                hp_list[j] = hp_list[j + 1];
                hp_list[j + 1] = temp;
            }
        }
    }
}

void sortByRAM(int ascending) {
    for (int i = 0; i < hp_count - 1; i++) {
        for (int j = 0; j < hp_count - i - 1; j++) {
            int ram1 = extractRAMValue(hp_list[j].ram);
            int ram2 = extractRAMValue(hp_list[j + 1].ram);
            int swap = ascending ? (ram1 > ram2) : (ram1 < ram2);
            if (swap) {
                iPhone temp = hp_list[j];
                hp_list[j] = hp_list[j + 1];
                hp_list[j + 1] = temp;
            }
        }
    }
}

void quickSort() { 
    printDivider();
    printf("1. Sort by Tahun Rilis\n");
    printf("2. Sort by Baterai (mAh)\n");
    printf("3. Sort by RAM\n");
    printf("4. Sort by Harga Baru\n");
    printf("5. Sort by Harga Second\n");
    printf("Pilih (0 untuk skip): ");
    
    int pilihan;
    if (scanf("%d", &pilihan) != 1) {
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    if (pilihan == 0) return;
    
    if (pilihan >= 1 && pilihan <= 5) {
        printf("Urutan (1=Ascending, 2=Descending): ");
        int urutan;
        if (scanf("%d", &urutan) != 1) {
            clearInputBuffer();
            return;
        }
        clearInputBuffer();
        
        int ascending = (urutan == 1);
        
        switch(pilihan) {
            case 1:
                sortByYear(ascending);
                printf("[OK] Sorted by Year!\n");
                break;
            case 2:
                sortByBattery(ascending);
                printf("[OK] Sorted by Battery!\n");
                break;
            case 3:
                sortByRAM(ascending);
                printf("[OK] Sorted by RAM!\n");
                break;
            case 4:
                sortByNewPrice(ascending);
                printf("[OK] Sorted by New Price!\n");
                break;
            case 5:
                sortBySecondPrice(ascending);
                printf("[OK] Sorted by Second Price!\n");
                break;
        }
    }
}

void main_menu() {
    int pilihan;
    char *filename = "daftarhp.txt";
    
    do {
        clearScreen();
        printHeader("iPHONE STORE SYSTEM");
        printf("  1. Buy HP\n");
        printf("  2. Sell HP\n");
        printf("  3. Riwayat Transaksi\n");
        printf("  4. Exit\n");
        printDivider();
        printf("Select menu: ");
        
        if (scanf("%d", &pilihan) != 1) {
            clearInputBuffer();
            printf("\n[!] Input tidak valid! Press Enter...");
            getchar();
            continue;
        }
        clearInputBuffer();
        
        switch(pilihan) {
            case 1:
                menuBuy();
                break;
            case 2:
                menuSell();
                break;
            case 3:
                lihatTransaksi();
                break;
            case 4:
                saveData(filename);
                printf("\n[OK] Program exited. Goodbye!\n");
                break;
            default:
                printf("\n[!] Pilihan tidak valid! Press Enter...");
                getchar();
        }
    } while (pilihan != 4);
}

void menuBuy() {
    int pilihan;
    do {
        clearScreen();
        printHeader("BUY MENU");
        printf("  1. Lihat Daftar HP\n");
        printf("  2. Beli HP\n");
        printf("  3. Kembali ke Menu Utama\n");
        printDivider();
        printf("Pilih: ");
        
        if (scanf("%d", &pilihan) != 1) {
            clearInputBuffer();
            printf("\n[!] Input tidak valid! Press Enter...");
            getchar();
            continue;
        }
        clearInputBuffer();
        
        switch (pilihan) {
            case 1:
                doyourhellajob();
                break;
            case 2:
                beliHP();
                break;
            case 3:
                return;
            default:
                printf("\n[!] Pilihan tidak valid! Press Enter...");
                getchar();
        }
    } while (pilihan != 3);
}

void menuSell() {
    int pilihan;
    
    do {
        clearScreen();
        printHeader("SELL MENU");
        printf("  1. Tambah Data HP untuk Dijual\n");
        printf("  2. Lihat Daftar HP\n");
        printf("  3. Kembali ke Menu Utama\n");
        printDivider();
        printf("Pilih: ");
        
        if (scanf("%d", &pilihan) != 1) {
            clearInputBuffer();
            printf("\n[!] Input tidak valid! Press Enter...");
            getchar();
            continue;
        }
        clearInputBuffer();
        
        switch(pilihan) {
            case 1:
                tambahHP();
                break;
            case 2:
                doyourhellajob();
                break;
            case 3:
                return;
            default:
                printf("\n[!] Pilihan tidak valid! Press Enter...");
                getchar();
        }
    } while (pilihan != 3);
}

void tampilkanDaftarHP() {
    if (hp_count == 0) {
        printf("\n[!] Tidak ada data HP tersedia.\n");
        return;
    }
    
    printf("\n");
    for (int i = 0; i < 105; i++) printf("=");
    printf("\n");
    printf("%-3s %-17s %-7s %-10s %-11s %-5s %-7s %-14s %-14s\n", 
           "No", "Model", "RAM", "Storage", "Chip", "Year", "Battery", "New", "Second");
    for (int i = 0; i < 105; i++) printf("-");
    printf("\n");
    
    char new_price_str[30], second_price_str[30];
    
    for (int i = 0; i < hp_count; i++) {
        formatRupiah(hp_list[i].new_price, new_price_str);
        formatRupiah(hp_list[i].second_price, second_price_str);
        
        char short_name[18];
        if (strlen(hp_list[i].name) > 16) {
            strncpy(short_name, hp_list[i].name, 14);
            short_name[14] = '.';
            short_name[15] = '.';
            short_name[16] = '\0';
        } else {
            strcpy(short_name, hp_list[i].name);
        }
        
        char short_chip[12];
        if (strlen(hp_list[i].chip) > 10) {
            strncpy(short_chip, hp_list[i].chip, 8);
            short_chip[8] = '.';
            short_chip[9] = '.';
            short_chip[10] = '\0';
        } else {
            strcpy(short_chip, hp_list[i].chip);
        }
        
        printf("%-3d %-17s %-7s %-10s %-11s %-5d %-7d %-14s %-14s\n",
               i + 1,
               short_name,
               hp_list[i].ram,
               hp_list[i].storage,
               short_chip,
               hp_list[i].year,
               hp_list[i].battery,
               new_price_str,
               second_price_str);
    }
    for (int i = 0; i < 105; i++) printf("-");
    printf("\n");
}

void beliHP() {
    if (hp_count == 0) {
        printf("\n[!] Tidak ada HP untuk dibeli.\n");
        printf("Press Enter...");
        getchar();
        return;
    }
    
    clearScreen();
    tampilkanDaftarHP();
    
    int pilihan;
    char kondisi;
    
    printf("\nMasukkan nomor HP (0 untuk batal): ");
    if (scanf("%d", &pilihan) != 1) {
        clearInputBuffer();
        printf("\n[!] Input tidak valid!\n");
        printf("Press Enter...");
        getchar();
        return;
    }
    clearInputBuffer();
    
    if (pilihan == 0) return;
    
    if (pilihan < 1 || pilihan > hp_count) {
        printf("\n[!] Nomor tidak valid!\n");
        printf("Press Enter...");
        getchar();
        return;
    }
    
    printf("Kondisi (N=New, S=Second): ");
    scanf(" %c", &kondisi);
    clearInputBuffer();
    
    Transaction trans;
    strcpy(trans.transaction_type, "BUY");
    strcpy(trans.phone_model, hp_list[pilihan - 1].name);
    
    if (kondisi == 'N' || kondisi == 'n') {
        strcpy(trans.condition, "NEW");
        trans.price = hp_list[pilihan - 1].new_price;
    } else if (kondisi == 'S' || kondisi == 's') {
        strcpy(trans.condition, "SECOND");
        trans.price = hp_list[pilihan - 1].second_price;
    } else {
        printf("\n[!] Kondisi tidak valid!\n");
        printf("Press Enter...");
        getchar();
        return;
    }
    
    inputCustomerData(&trans);
    saveTransaction(trans);
    
    char harga_str[30];
    formatRupiah(trans.price, harga_str);
    
    clearScreen();
    printHeader("TRANSAKSI BERHASIL!");
    printf("Transaction ID : %s\n", trans.transaction_id);
    printf("Customer       : %s\n", trans.customer_name);
    printf("HP             : %s (%s)\n", trans.phone_model, trans.condition);
    printf("Harga          : %s\n", harga_str);
    printf("Pembayaran     : %s\n", trans.payment_method);
    printDivider();
    printf("\nPress Enter...");
    getchar();
}

void tambahHP() {
    if (hp_count >= 100) {
        printf("\n[!] Database penuh!\n");
        printf("Press Enter...");
        getchar();
        return;
    }
    
    clearScreen();
    printHeader("TAMBAH DATA iPHONE");
    
    iPhone new_hp;
    int name_valid = 0;
    while(!name_valid){
     if (!validateString("Nama Model: ", new_hp.name, sizeof(new_hp.name))) {
        printf("Press Enter...");
        getchar();
        return;
     }
     if (validateChipModel(new_hp.name)) {
            name_valid = 1;
        }
   }
    int storage_value;
    if (!validateStorage(&storage_value)) {      // Validasi STORAGE dengan batasan 1-9999
        printf("Press Enter...");
        getchar();
        return;
    }
    sprintf(new_hp.storage, "%dGB", storage_value);
    
    int chip_valid = 0;
    while (!chip_valid) {
        if (!validateString("Chip (contoh: A15 Bionic): ", new_hp.chip, sizeof(new_hp.chip))) { // Validasi Chip dengan format "HARUS ADA MINIMAL 1 CHAR DAN 1 INT
            printf("Press Enter...");
            getchar();
            return;
        }
        if (validateChipModel(new_hp.chip)) {
            chip_valid = 1;
        }
    }
    
    if (!validateYear("Tahun Rilis (contoh: 2023): ", &new_hp.year)) {
        printf("Press Enter...");
        getchar();
        return;
    }
    
    if (!validatePositiveInt("Kapasitas Baterai (mAh): ", &new_hp.battery)) {
        printf("Press Enter...");
        getchar();
        return;
    }
    
    if (!validatePositiveLongLong("Harga Baru (Rp): ", &new_hp.new_price)) {
        printf("Press Enter...");
        getchar();
        return;
    }
    
    if (!validatePositiveLongLong("Harga Second (Rp): ", &new_hp.second_price)) {
        printf("Press Enter...");
        getchar();
        return;
    }
    
    hp_list[hp_count++] = new_hp;
    
    printf("\n[OK] Data berhasil ditambahkan!\n");
    saveData("daftarhp.txt");
    printf("Press Enter...");
    getchar();
}

void loadData(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("[INFO] File data tidak ditemukan. Database kosong.\n");
        return;
    }
    
    char line[256];
    fgets(line, sizeof(line), file);
    
    hp_count = 0;
    while (fscanf(file, "%[^,],%[^,],%[^,],%[^,],%d,%d,%lld,%lld\n",
                  hp_list[hp_count].name,
                  hp_list[hp_count].ram,
                  hp_list[hp_count].storage,
                  hp_list[hp_count].chip,
                  &hp_list[hp_count].year,
                  &hp_list[hp_count].battery,
                  &hp_list[hp_count].new_price,
                  &hp_list[hp_count].second_price) == 8) {
        hp_count++;
        if (hp_count >= 100) break;
    }
    
    fclose(file);
    printf("[OK] Loaded %d iPhone records.\n", hp_count);
}

void saveData(char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("[!] Error: Tidak bisa menyimpan data!\n");
        return;
    }
    
    fprintf(file, "NAME,RAM,STORAGE,CHIPSET,TAHUN_TERBIT,BATERAI(mAh),HARGA_BARU,HARGA_SECOND\n");
    
    for (int i = 0; i < hp_count; i++) {
        fprintf(file, "%s,%s,%s,%s,%d,%d,%lld,%lld\n",
                hp_list[i].name,
                hp_list[i].ram,
                hp_list[i].storage,
                hp_list[i].chip,
                hp_list[i].year,
                hp_list[i].battery,
                hp_list[i].new_price,
                hp_list[i].second_price);
    }
    
    fclose(file);
}

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

void cariHP() {
    char keyword[50];
    printf("Cari model iPhone: ");
    if (!validateString("", keyword, sizeof(keyword))) {
        return;
    }
    
    toLowerCase(keyword);

    int found = 0;
    printf("\n");
    printHeader("HASIL PENCARIAN");

    char new_price_str[30], second_price_str[30];
    
    for (int i = 0; i < hp_count; i++) {
        char name_lower[50];
        strcpy(name_lower, hp_list[i].name);
        toLowerCase(name_lower);
        
        if (strstr(name_lower, keyword) != NULL) {
            if (!found) {
                for (int j = 0; j < 105; j++) printf("-");
                printf("\n");
                printf("%-3s %-17s %-7s %-10s %-11s %-5s %-7s %-14s %-14s\n", 
                       "No", "Model", "RAM", "Storage", "Chip", "Year", "Battery", "New Price", "Second Price");
                for (int j = 0; j < 105; j++) printf("-");
                printf("\n");
            }
            
            formatRupiah(hp_list[i].new_price, new_price_str);
            formatRupiah(hp_list[i].second_price, second_price_str);
            
            char short_name[18];
            if (strlen(hp_list[i].name) > 16) {
                strncpy(short_name, hp_list[i].name, 14);
                short_name[14] = '.';
                short_name[15] = '.';
                short_name[16] = '\0';
            } else {
                strcpy(short_name, hp_list[i].name);
            }
            
            char short_chip[12];
            if (strlen(hp_list[i].chip) > 10) {
                strncpy(short_chip, hp_list[i].chip, 8);
                short_chip[8] = '.';
                short_chip[9] = '.';
                short_chip[10] = '\0';
            } else {
                strcpy(short_chip, hp_list[i].chip);
            }
            
            printf("%-3d %-17s %-7s %-10s %-11s %-5d %-7d %-14s %-14s\n",
                   i + 1,
                   short_name,
                   hp_list[i].ram,
                   hp_list[i].storage,
                   short_chip,
                   hp_list[i].year,
                   hp_list[i].battery,
                   new_price_str,
                   second_price_str);
            
            found = 1;
        }
    }
    
    if (!found) {
        printf("[!] Tidak ditemukan iPhone dengan keyword '%s'\n", keyword);
    } else {
        for (int i = 0; i < 105; i++) printf("-");
        printf("\n");
    }
}

void doyourhellajob() {
    clearScreen();
    
    // Tampilkan daftar HP terlebih dahulu
    printHeader("DAFTAR iPHONE");
    tampilkanDaftarHP();
    
    // Kemudian beri pilihan ke user
    printf("\n");
    printDivider();
    printf("1. Sort Data\n");
    printf("2. Cari berdasarkan model\n");
    printf("0. Kembali\n");
    printDivider();
    printf("Pilih: ");
    
    int pilihan;
    if (scanf("%d", &pilihan) != 1) {
        clearInputBuffer();
        printf("\n[!] Input tidak valid!\n");
        printf("Press Enter...");
        getchar();
        return;
    }
    clearInputBuffer();
    
    if (pilihan == 0) return;
    
    switch(pilihan) {
        case 1:
            quickSort();
            printf("\n");
            tampilkanDaftarHP();
            break;
        case 2:
            cariHP();
            break;
        default:
            printf("\n[!] Pilihan tidak valid!\n");
    }
    
    printf("\nPress Enter...");
    getchar();
}

void lihatTransaksi() {
    clearScreen();
    printHeader("RIWAYAT TRANSAKSI");
    
    FILE *file = fopen("transaksi.txt", "r");
    if (file == NULL) {
        printf("[!] Belum ada transaksi.\n");
        printf("\nPress Enter...");
        getchar();
        return;
    }
    
    char line[1000];
    int count = 0;
    
    fgets(line, sizeof(line), file);
    
    printf("\n");
    for (int i = 0; i < 120; i++) printf("=");
    printf("\n");
    printf("%-20s %-11s %-9s %-20s %-18s %-8s %-15s\n",
           "Transaction ID", "Date", "Time", "Customer", "Phone Model", "Type", "Price");
    for (int i = 0; i < 120; i++) printf("-");
    printf("\n");
    
    while (fgets(line, sizeof(line), file)) {
        Transaction trans;
        char price_str[30];
        
        sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%lld",
               trans.transaction_id,
               trans.date,
               trans.time,
               trans.customer_name,
               trans.phone,
               trans.email,
               trans.address,
               trans.payment_method,
               trans.transaction_type,
               trans.phone_model,
               trans.condition,
               &trans.price);
        
        formatRupiah(trans.price, price_str);
        
        char short_name[21];
        if (strlen(trans.customer_name) > 19) {
            strncpy(short_name, trans.customer_name, 17);
            short_name[17] = '.';
            short_name[18] = '.';
            short_name[19] = '\0';
        } else {
            strcpy(short_name, trans.customer_name);
        }
        
        char short_model[19];
        if (strlen(trans.phone_model) > 17) {
            strncpy(short_model, trans.phone_model, 15);
            short_model[15] = '.';
            short_model[16] = '.';
            short_model[17] = '\0';
        } else {
            strcpy(short_model, trans.phone_model);
        }
        
        printf("%-20s %-11s %-9s %-20s %-18s %-8s %-15s\n",
               trans.transaction_id,
               trans.date,
               trans.time,
               short_name,
               short_model,
               trans.transaction_type,
               price_str);
        
        count++;
    }
    
    fclose(file);
    
    for (int i = 0; i < 120; i++) printf("-");
    printf("\n");
    printf("Total transaksi: %d\n", count);
    printf("\nPress Enter...");
    getchar();
}
