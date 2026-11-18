# Vývojářská dokumentace

Přehled pro vývojáře: jak se projekt překládá, jak je rozdělený a jak funguje jeho základ (datové typy, spuštění a hlavní nabídka). Pravidla psaní kódu a formát souboru jsou v [ARCHITEKTURA.md](ARCHITEKTURA.md).

## Překlad

```
make          # vytvoří program festival
make clean    # smaže program
```

Překládá se přes `gcc -std=c99 -Wall -Wextra -Iinclude` všech souborů `src/*.c`. Kód, který vypisuje varování, se nemerguje.

## Struktura projektu

```
include/   hlavičky: datové typy (festival.h) a rozhraní modulů
src/       zdrojové soubory modulů
docs/      ARCHITEKTURA.md, VYVOJARSKA.md, TESTY.md
Makefile
```

| Modul | Soubory | Úloha |
|---|---|---|
| základ | `festival.h`, `festival.c` | datové typy, inicializace, texty chyb |
| spuštění | `main.c` | načtení dat, zakládání festivalu, uložení při ukončení |
| hlavní nabídka | `menu.h`, `menu.c` | zakládání festivalu a hlavní menu |
| vstup | `input.h`, `input.c` | čtení vstupu od uživatele |
| interpreti | `interpret.h`, `interpret.c` | správa interpretů |
| program | `program.h`, `program.c` | scény a vystoupení |
| vstupenky | `vstupenky.h`, `vstupenky.c` | kapacita a prodej |
| ukládání | `storage.h`, `storage.c` | soubor `festival.txt` |

## Datové typy (`festival.h`)

Všechna data programu jsou v jedné struktuře `Festival` a každá funkce, která s nimi pracuje, dostane ukazatel `Festival *f`. Soubor `festival.h` používají všechny moduly, jeho změny proto schvaluje správce architektury.

### Konstanty

| Konstanta | Hodnota | Význam |
|---|---|---|
| `MAX_TEXT` | 64 | nejdelší text včetně `'\0'` (název, žánr, země, scéna) |
| `MAX_SCEN` | 10 | nejvíc scén |
| `MAX_DNI` | 14 | nejvíc dní festivalu |

### Návratové kódy (`Vysledek`)

Funkce, které mění data, vracejí `Vysledek`. Text chyby pro uživatele vrací `vysledek_text()`.

| Kód | Kdy nastane |
|---|---|
| `OK` | v pořádku |
| `CHYBA_VSTUP` | prázdný text, záporné číslo, hodnota mimo rozsah |
| `CHYBA_DUPLICITA` | interpret se stejným názvem už existuje |
| `CHYBA_NENALEZENO` | interpret neexistuje |
| `CHYBA_CAS` | konec před začátkem, špatný den |
| `CHYBA_KOLIZE` | scéna je v tu dobu obsazená |
| `CHYBA_INTERPRET_HRAJE` | interpret v tu dobu už hraje, i na jiné scéně |
| `CHYBA_KAPACITA` | tolik vstupenek už není k dispozici |
| `CHYBA_PAMET` | selhal `malloc`/`realloc` |
| `CHYBA_SOUBOR` | soubor nelze otevřít nebo zapsat |
| `CHYBA_FORMAT` | soubor existuje, ale je poškozený (chybí řádek `FESTIVAL`) |

### Struktury

- **`Interpret`**: `id` (přiděluje se automaticky od 1), `nazev` (nesmí se opakovat bez ohledu na velikost písmen), `zanr`, `zeme`.
- **`Vystoupeni`**: `id`, `id_interpreta` (odkaz na `Interpret.id`, ne na index), `den` (1 až `pocet_dni`), `zacatek` a `konec` (minuty od půlnoci, `20:30` = 1230, nejvíc 1440) a `scena` (index do `Festival.sceny`).
- **`Festival`**: název, počet dní, pole scén, dynamická pole interpretů a vystoupení (každé s počtem, alokovanou kapacitou a dalším `id`), `kapacita` a `prodano` a příznak `zmeneno` (1 = jsou neuložené změny).

### Funkce

| Funkce | Co dělá |
|---|---|
| `festival_init(f)` | vše vynuluje, další `id` nastaví na 1 |
| `festival_uvolni(f)` | uvolní dynamická pole a znovu inicializuje strukturu |
| `vysledek_text(v)` | vrátí text chyby pro uživatele |

## Spuštění programu (`main.c`)

1. `festival_init` připraví prázdný festival.
2. `storage_nacti` zkusí načíst `festival.txt`. Pokud se to nepodaří, zahodí se napůl načtená data.
3. Poškozený soubor (`CHYBA_FORMAT`) se přesune do `festival.txt.bak` a program ohlásí, že zakládá nový festival. Pokud zálohu nejde vytvořit, ohlásí to také. Chybějící soubor jen vede k založení nového festivalu.
4. `menu_zalozeni_festivalu` se zeptá na údaje nového festivalu.
5. `menu_hlavni` běží, dokud uživatel nezvolí Konec.
6. Při neuložených změnách (`f.zmeneno`) se program zeptá, jestli je uložit.
7. `festival_uvolni` uvolní paměť.

Ukládání probíhá přes dočasný soubor `festival.txt.tmp`, který po dokončení nahradí původní. Přerušené ukládání tak původní data nezničí.

## Hlavní nabídka (`menu.c`)

- **`menu_zalozeni_festivalu`** se používá při prvním spuštění. Postupně se ptá na název festivalu, počet dní (1 až `MAX_DNI`), počet scén (1 až `MAX_SCEN`) a jejich názvy a na kapacitu. Po dokončení nastaví `zmeneno = 1`.
- **`menu_hlavni`** nabízí: 1) Interpreti, 2) Program, 3) Vstupenky, 4) Uložit data, 0) Konec. Vstup jde vždy přes `input.h`, na konci vstupu (Ctrl+Z / Ctrl+D) se menu hned ukončí.

## Testování

Program se testuje ručně podle 16 scénářů ze zadání. Každý scénář se spouští na testovacím festivalu (2 dny, scény Hlavni a Mala, kapacita 100) a vstup se zadává přes stdin. Výsledky jsou v [TESTY.md](TESTY.md).

| Oblast | Scénáře | Co se ověřuje |
|---|---|---|
| Interpreti | 1–4 | přidání, duplicitní název bez ohledu na velikost písmen, hledání existujícího a neexistujícího |
| Program | 5–8, 15 | vystoupení, neexistující interpret, kolize scény, konec před začátkem, seřazený výpis |
| Vstupenky | 9–12 | prodej, přeprodej, záporný počet, text místo čísla |
| Ukládání a ukončení | 13, 14, 16 | uložení, načtení po novém spuštění, dotaz na uložení při ukončení |

Kromě scénářů se ověřují i okrajové případy: název s `;` nebo prázdný, den mimo rozsah, neplatný čas (`25:00`, `12:60`), stejný interpret na dvou scénách ve stejný čas, kapacita nižší než prodáno, chybějící nebo poškozený `festival.txt` a vadné řádky v souboru.

Při změně kódu se testy znovu procházejí ručně a výsledky se zapisují do `TESTY.md`.
