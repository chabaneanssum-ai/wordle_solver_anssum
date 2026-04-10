#ifndef FILTRE_H
#define FILTRE_H

#include <stdbool.h>

bool filtre_avance(const char *mot, const char *include, const char *exclude, const char *prefix, const char *substring);

#endif

