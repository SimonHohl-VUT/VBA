#include <stdio.h>
#include <stdlib.h>
#include <pwd.h>
#include <sys/types.h>

void ziskejUidPodleJmenaSChybami(const char* jmenoUctu) {
    struct passwd *pw = getpwnam(jmenoUctu);

    if (pw != NULL) {
        uid_t uid = pw->pw_uid;

        // ÚMYSLNÁ CHYBA 1: Alokujeme pouze 2 byty paměti. 
        // Ale číslo (např. "1000") a ukončovací znak '\0' zaberou více místa!
        char* vysledneTextoveUid = (char*)malloc(2 * sizeof(char));
        
        if (vysledneTextoveUid != NULL) {
            // Valgrind zde nahlásí "Invalid write", protože zapisujeme za hranici 2 bytů
            snprintf(vysledneTextoveUid, 32, "%d", (int)uid);
            printf("Nalezene UID (jako retezec): %s\n", vysledneTextoveUid);

            // ÚMYSLNÁ CHYBA 2: Zakomentované free() podle zadání úkolu
            // Tímto vznikne "Memory leak" (definitely lost)
            // free(vysledneTextoveUid); 
            
            printf("[TEST] Pamet NEBYLA uvolnena!\n");
        }
    }
}

int main(void) {
    printf("--- Spoustim test s chybami ---\n");
    ziskejUidPodleJmenaSChybami("codespace"); // Codespace uživatel má obvykle UID 1000
    
    return EXIT_SUCCESS;
}