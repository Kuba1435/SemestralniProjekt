/*
 * storage.c - ukladani a nacitani dat
 * Vlastnik: Bojda Bogdan
 * Format souboru viz docs/ARCHITEKTURA.md.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"
#include "interpret.h"
#include "program.h"
#include "vstupenky.h"
#include "input.h"

#define MAX_LINE 1024
#define MAX_POLI 10

/* Rozdeli radek podle ';' primo v bufferu. Vraci pocet poli, -1 kdyz je jich moc. */
static int rozdel_radek(char *radek, char *pole[], int max_poli)
{
    int pocet = 0;
    char *start = radek;

    for (char *p = radek; *p != '\0'; p++) {
        if (*p == ';') {
            if (pocet >= max_poli) return -1;
            *p = '\0';
            pole[pocet++] = start;
            start = p + 1;
        }
    }
    if (pocet >= max_poli) return -1;
    pole[pocet++] = start;
    return pocet;
}

/* Vraci 1, kdyz je cely text cele cislo. */
static int parsuj_int(const char *str, int *vysledek)
{
    char *end;
    long val = strtol(str, &end, 10);
    if (end == str || *end != '\0') {
        return 0;
    }
    *vysledek = (int)val;
    return 1;
}

/* Zapise vsechna data do otevreneho souboru (poradi viz docs/ARCHITEKTURA.md). */
static Vysledek zapis_data(Festival *f, FILE *fp)
{
    if (fprintf(fp, "FESTIVAL;%s;%d\n", f->nazev, f->pocet_dni) < 0) return CHYBA_SOUBOR;
    if (fprintf(fp, "VSTUPENKY;%d;%d\n", f->kapacita, f->prodano) < 0) return CHYBA_SOUBOR;

    for (int i = 0; i < f->pocet_scen; i++) {
        if (fprintf(fp, "SCENA;%s\n", f->sceny[i]) < 0) return CHYBA_SOUBOR;
    }
    for (int i = 0; i < f->pocet_interpretu; i++) {
        Interpret *it = &f->interpreti[i];
        if (fprintf(fp, "INTERPRET;%d;%s;%s;%s\n", it->id, it->nazev, it->zanr, it->zeme) < 0)
            return CHYBA_SOUBOR;
    }
    for (int i = 0; i < f->pocet_vystoupeni; i++) {
        Vystoupeni *v = &f->vystoupeni[i];
        if (fprintf(fp, "VYSTOUPENI;%d;%d;%d;%d;%d;%d\n",
                    v->id, v->id_interpreta, v->den, v->zacatek, v->konec, v->scena) < 0)
            return CHYBA_SOUBOR;
    }
    return OK;
}

/* Zapisuje se do "<soubor>.tmp" a az hotovy soubor nahradi ten puvodni,
 * takze pad nebo plny disk uprostred ukladani puvodni data neznici. */
Vysledek storage_uloz(Festival *f, const char *soubor)
{
    char tmp[256];

    if (snprintf(tmp, sizeof(tmp), "%s.tmp", soubor) >= (int)sizeof(tmp)) {
        return CHYBA_SOUBOR;
    }

    FILE *fp = fopen(tmp, "w");
    if (fp == NULL) {
        return CHYBA_SOUBOR;
    }

    Vysledek v = zapis_data(f, fp);
    if (fclose(fp) != 0) {
        v = CHYBA_SOUBOR;
    }
    if (v != OK) {
        remove(tmp);
        return v;
    }

    /* rename na existujici soubor na Windows selze, proto druhy pokus po remove */
    if (rename(tmp, soubor) != 0) {
        remove(soubor);
        if (rename(tmp, soubor) != 0) {
            return CHYBA_SOUBOR;    /* hotova data zustala v .tmp */
        }
    }

    f->zmeneno = 0;
    return OK;
}

/* Prejmenuje poskozeny soubor na .bak, aby se neprepsal. */
Vysledek storage_zalohuj(const char *soubor)
{
    char bak[256];

    if (snprintf(bak, sizeof(bak), "%s.bak", soubor) >= (int)sizeof(bak)) {
        return CHYBA_SOUBOR;
    }
    remove(bak);
    return (rename(soubor, bak) == 0) ? OK : CHYBA_SOUBOR;
}

/* Nacte data ze souboru. Kazdy radek se rozdeli podle ';' a podle prvniho
 * pole se pozna typ zaznamu (FESTIVAL, SCENA, INTERPRET, ...). Zaznamy se
 * vkladaji pres *_pridej, takze se kontroluji stejne jako vstup z menu.
 * Vadny radek se preskoci s varovanim, bez radku FESTIVAL vrati CHYBA_FORMAT. */
Vysledek storage_nacti(Festival *f, const char *soubor)
{
    FILE *fp = fopen(soubor, "r");
    if (fp == NULL) {
        return CHYBA_SOUBOR;
    }

    festival_uvolni(f);

    char buf[MAX_LINE];
    char *pole[MAX_POLI];
    int cislo_radku = 0;
    int festival_nacten = 0;

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        cislo_radku++;
        size_t len = strlen(buf);

        /* prilis dlouhy radek - zbytek zahodit */
        if (len == sizeof(buf) - 1 && buf[len - 1] != '\n') {
            int c;
            while ((c = fgetc(fp)) != '\n' && c != EOF);
            printf("Varovani: radek %d je poskozeny, preskakuji.\n", cislo_radku);
            continue;
        }

        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[--len] = '\0';
        }
        if (len == 0) {
            continue;
        }

        int pocet_poli = rozdel_radek(buf, pole, MAX_POLI);
        if (pocet_poli <= 0) {
            printf("Varovani: radek %d je poskozeny, preskakuji.\n", cislo_radku);
            continue;
        }

        int ok = 0;
        if (strcmp(pole[0], "FESTIVAL") == 0) {
            int dni;
            if (!festival_nacten && pocet_poli == 3 &&
                text_je_platny(pole[1]) && strlen(pole[1]) < MAX_TEXT &&
                parsuj_int(pole[2], &dni) && dni >= 1 && dni <= MAX_DNI) {
                strcpy(f->nazev, pole[1]);
                f->pocet_dni = dni;
                festival_nacten = 1;
                ok = 1;
            }
        } else if (strcmp(pole[0], "VSTUPENKY") == 0) {
            int kap, prod;
            if (pocet_poli == 3 &&
                parsuj_int(pole[1], &kap) && kap >= 0 &&
                parsuj_int(pole[2], &prod) && prod >= 0 && prod <= kap) {
                f->kapacita = kap;
                f->prodano = prod;
                ok = 1;
            }
        } else if (strcmp(pole[0], "SCENA") == 0) {
            ok = pocet_poli == 2 && scena_pridej(f, pole[1]) == OK;
        } else if (strcmp(pole[0], "INTERPRET") == 0) {
            int id;
            ok = pocet_poli == 5 &&
                 parsuj_int(pole[1], &id) && id > 0 &&
                 interpret_pridej(f, id, pole[2], pole[3], pole[4]) == OK;
        } else if (strcmp(pole[0], "VYSTOUPENI") == 0) {
            int id, id_int, den, zacatek, konec, scena;
            ok = pocet_poli == 7 &&
                 parsuj_int(pole[1], &id) && id > 0 &&
                 parsuj_int(pole[2], &id_int) &&
                 parsuj_int(pole[3], &den) &&
                 parsuj_int(pole[4], &zacatek) &&
                 parsuj_int(pole[5], &konec) &&
                 parsuj_int(pole[6], &scena) &&
                 vystoupeni_pridej(f, id, id_int, den, zacatek, konec, scena) == OK;
        }

        if (!ok) {
            printf("Varovani: radek %d je poskozeny, preskakuji.\n", cislo_radku);
        }
    }

    fclose(fp);

    if (!festival_nacten) {
        festival_uvolni(f);
        return CHYBA_FORMAT;
    }

    f->zmeneno = 0;
    return OK;
}
