/*
 * menu.c - hlavni nabidka a zalozeni festivalu
 * Vlastnik: Jakub
 */
#include <stdio.h>
#include "menu.h"
#include "input.h"
#include "interpret.h"
#include "program.h"
#include "vstupenky.h"
#include "storage.h"

/* Pri prvnim spusteni se zepta na nazev, dny, sceny a kapacitu. */
void menu_zalozeni_festivalu(Festival *f)
{
    int pocet_scen, kapacita;
    char nazev[MAX_TEXT];
    char vyzva[64];
    Vysledek v;

    printf("\n--- Zalozeni noveho festivalu ---\n");

    if (!nacti_text("Nazev festivalu: ", f->nazev, MAX_TEXT)) return;
    if (!nacti_cislo("Pocet dni festivalu: ", 1, MAX_DNI, &f->pocet_dni)) return;
    if (!nacti_cislo("Pocet scen: ", 1, MAX_SCEN, &pocet_scen)) return;

    for (int i = 0; i < pocet_scen; i++) {
        sprintf(vyzva, "Nazev %d. sceny: ", i + 1);
        while (1) {
            if (!nacti_text(vyzva, nazev, MAX_TEXT)) return;
            v = scena_pridej(f, nazev);
            if (v == OK) break;
            printf("Chyba: %s\n", vysledek_text(v));
        }
    }

    if (!nacti_cislo("Kapacita festivalu (pocet vstupenek): ", 0, 1000000, &kapacita)) return;
    vstupenky_nastav_kapacitu(f, kapacita);

    f->zmeneno = 1;
    printf("Festival byl zalozen.\n");
}

/* Hlavni nabidka, bezi dokud uzivatel nezvoli Konec. */
void menu_hlavni(Festival *f)
{
    int volba;
    Vysledek v;

    while (1) {
        printf("\n=== %s ===\n", f->nazev);
        printf("1) Interpreti\n");
        printf("2) Program\n");
        printf("3) Vstupenky\n");
        printf("4) Ulozit data\n");
        printf("0) Konec\n");

        if (!nacti_cislo("Vyberte akci: ", 0, 4, &volba)) return;

        if (volba == 0) {
            return;
        } else if (volba == 1) {
            menu_interpreti(f);
        } else if (volba == 2) {
            menu_program(f);
        } else if (volba == 3) {
            menu_vstupenky(f);
        } else if (volba == 4) {
            v = storage_uloz(f, SOUBOR_DATA);
            if (v == OK) printf("Data ulozena.\n");
            else         printf("Chyba: %s\n", vysledek_text(v));
        }
    }
}
