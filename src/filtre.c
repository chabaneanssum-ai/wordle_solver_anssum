#include <stdio.h>
#include <string.h>
#include "getABBD.h"
#include "filtre.h"

bool filtre_avance(const char *mot, const char *include, const char *exclude, const char *prefix, const char *substring) {
    // Vérifie les lettres à inclure
    for (int i = 0; include[i] != '\0'; i++) {
        if (strchr(mot, include[i]) == NULL) {
            return false;
        }
    }

    // Vérifie les lettres à exclure
    for (int i = 0; exclude[i] != '\0'; i++) {
        if (strchr(mot, exclude[i]) != NULL) {
            return false;
        }
    }

    // Vérifie le préfixe
    if (strlen(prefix) > 0) {
        if (strncmp(mot, prefix, strlen(prefix)) != 0) {
            return false;
        }
    }

    // Vérifie le substring
    if (strlen(substring) > 0) {
        if (strstr(mot, substring) == NULL) {
            return false;
        }
    }

    return true;
}

