# Vývojářská dokumentace

Jak se projekt překládá a co je ve kterém souboru. Datový model, pravidla a průběh programu jsou v [ARCHITEKTURA.md](ARCHITEKTURA.md).

## Překlad

`make` vytvoří program `festival`, `make clean` ho smaže. Překládá se `gcc -std=c99 -Wall -Wextra -Iinclude src/*.c`.

## Moduly

| Modul | Soubory | Úloha |
|---|---|---|
| základ | `festival.h`, `festival.c` | datové typy, inicializace, texty chyb |
| spuštění | `main.c` | načtení dat, založení festivalu, uložení při konci |
| hlavní nabídka | `menu.h`, `menu.c` | založení festivalu a hlavní menu |
| vstup | `input.h`, `input.c` | čtení vstupu od uživatele |
| interpreti | `interpret.h`, `interpret.c` | správa interpretů |
| program | `program.h`, `program.c` | scény a vystoupení |
| vstupenky | `vstupenky.h`, `vstupenky.c` | kapacita a prodej |
| ukládání | `storage.h`, `storage.c` | soubor `festival.txt` |

Co přesně dělá která funkce, je popsané v hlavičkových souborech v `include/`.

## Datové typy

V `festival.h` jsou struktury `Interpret`, `Vystoupeni` a `Festival` a limity `MAX_TEXT` (64), `MAX_SCEN` (10) a `MAX_DNI` (14).

Funkce, které mění data, vrací `Vysledek`: `OK`, nebo kód chyby (`CHYBA_DUPLICITA`, `CHYBA_KOLIZE`, `CHYBA_KAPACITA` a další). Text pro uživatele z něj udělá `vysledek_text()`.

## Spuštění a ukládání

Program po startu načte `festival.txt`. Když soubor chybí, založí nový festival. Poškozený soubor (chybí řádek `FESTIVAL`) nejdřív přejmenuje na `festival.txt.bak`, aby se data neztratila.

Ukládá se do `festival.txt.tmp` a ten pak nahradí původní soubor, takže přerušené ukládání stará data nezničí.

## Testování

Testuje se podle 16 scénářů ze zadání a několika okrajových případů (neplatný čas, poškozený soubor, kapacita nižší než prodané vstupenky). Ruční záznam je v [TESTY.md](TESTY.md).

Stejné scénáře jsou i jako automatické testy v `tests/`. Spouští se `make test`: ke každému testu se vypíše, co se zadává, a jestli prošel (✓) nebo ne (✗). Nový test je dvojice souborů v `tests/pripady` (vstup a očekávaný výstup), popis formátu je na začátku `tests/run.sh`.
