#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pwd.h>   
#include <sys/types.h>

void ziskejJmenoPodleTextovehoUid(const char* textoveUid) {
    printf("Hledam ucet pro textove UID: %s\n", textoveUid);

    uid_t uid = (uid_t)strtol(textoveUid, NULL, 10);

    struct passwd *pw = getpwuid(uid);

    if (pw != NULL) {
        printf("Nalezeny ucet: %s\n", pw->pw_name);
    } else {
        perror("Chyba pri hledani uctu");
    }
    
}

void ziskejUidPodleJmena(const char* jmenoUctu) {
    printf("\nHledam UID pro ucet: %s\n", jmenoUctu);

    struct passwd *pw = getpwnam(jmenoUctu);

    if (pw != NULL) {
        uid_t uid = pw->pw_uid;

        char* vysledneTextoveUid = (char*)malloc(32 * sizeof(char));
        
        if (vysledneTextoveUid != NULL) {
            snprintf(vysledneTextoveUid, 32, "%d", (int)uid);
            printf("Nalezene UID (jako retezec): %s\n", vysledneTextoveUid);

            free(vysledneTextoveUid); 
            vysledneTextoveUid = NULL;
        }
    } else {
        printf("Chyba: Ucet '%s' nenalezen.\n", jmenoUctu);
    }
}

int main(void) {
    char znameUid[] = "0";
    
    ziskejJmenoPodleTextovehoUid(znameUid);

    ziskejUidPodleJmena("root");    
    ziskejUidPodleJmena("codespace");
    ziskejUidPodleJmena("daemon");   
    ziskejUidPodleJmena("test_student");
    return EXIT_SUCCESS;
}