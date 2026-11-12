# Správa hudebního festivalu

Semestrálka v C, konzolový program na správu festivalu (interpreti, program, vstupenky). Data se ukládají do festival.txt.

Spuštění: `make` a pak `./festival`

## Tým a role

| Člen | Role | Zodpovídá za |
|---|---|---|
| **Jakub Macura** | vedoucí týmu, správce architektury | návrh architektury a datových typů, rozdělení úkolů, koordinace, slučování pull requestů do `main`, sjednocení záznamu testů, kontrola dokumentace a prezentace |
| **Filip Dvorský** | hlavní vývojář | implementace jádra programu, technické detaily kódu, code review |
| **Bojdan Bogdan** | hlavní vývojář | vstupenky a práce se soubory |
| **Saša Borunský** | vývojář, dokumentace | rozšíření programu, uživatelská a vývojářská dokumentace, prezentace |

## Co se dělalo

1. týden: Jakub udělal strukturu projektu, hlavičky a kostry souborů
2. týden: Filip udělal input.c, interpret.c, program.c a vstupenky.c
3. týden: Bojdan udělal ukládání a načítání (storage.c)
4. týden: Jakub dopsal hlavní menu (menu.c), prošli jsme všech 16 testů ze zadání

## Vývojový deník

Jakub Macura

**1. týden**
- Navrhl jsem strukturu projektu: datové typy ve `festival.h`, hlavičky všech modulů, kostry zdrojových souborů a `Makefile`.
- Do `docs/ARCHITEKTURA.md` jsem sepsal pravidla psaní kódu a formát souboru, aby mohl každý pracovat na svém modulu zvlášť.

**4. týden**
- Dopsal jsem hlavní menu v `menu.c` a prošli jsme testy ze zadání.

Filip Dvorský

**2. týden**
- Napsal jsem čtení vstupu od uživatele (`input.c`): načítání textu, čísel, času a odpovědi ano/ne s kontrolou špatných údajů.
- Napsal jsem správu interpretů (`interpret.c`) a scén a vystoupení (`program.c`) včetně kontroly kolizí a řazení programu.
- Napsal jsem práci se vstupenkami (`vstupenky.c`).
