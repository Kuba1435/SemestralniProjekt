/*
 * main.c - spusteni a ukonceni programu
 * Vlastnik: Jakub
 */
#include <stdio.h>
#include "festival.h"
#include "input.h"
#include "menu.h"
#include "storage.h"

/* Nacte data (nebo zalozi novy festival), spusti menu a pri konci nabidne ulozeni. */
int main(void)
{
    Festival f;
    int ulozit;
    Vysledek v;

    festival_init(&f);

    v = storage_nacti(&f, SOUBOR_DATA);
    if (v != OK) {
        festival_uvolni(&f);            /* zahodit pripadna napul nactena data */
        if (v == CHYBA_FORMAT && storage_zalohuj(SOUBOR_DATA) == OK) {
            printf("Soubor %s je poskozeny, puvodni jsem ulozil jako %s.bak. "
                   "Zakladame novy festival.\n", SOUBOR_DATA, SOUBOR_DATA);
        } else if (v == CHYBA_FORMAT) {
            printf("Soubor %s je poskozeny a nepodarilo se ho zazalohovat. "
                   "Zakladame novy festival.\n", SOUBOR_DATA);
        } else {
            printf("Ulozena data nenalezena. Zakladame novy festival.\n");
        }
        menu_zalozeni_festivalu(&f);
    }

    menu_hlavni(&f);

    if (f.zmeneno) {
        if (nacti_ano_ne("Mate neulozene zmeny. Ulozit? (a/n): ", &ulozit) && ulozit) {
            v = storage_uloz(&f, SOUBOR_DATA);
            if (v == OK) printf("Data ulozena.\n");
            else         printf("Chyba: %s\n", vysledek_text(v));
        }
    }

    festival_uvolni(&f);
    printf("Konec programu.\n");
    return 0;
}
