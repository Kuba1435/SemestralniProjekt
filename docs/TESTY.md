# Testy

Scénáře 1–16 ze zadání. Testovací festival: 2 dny, scény Hlavni a Mala, kapacita 100. Vstup se zadával přes stdin.
Automaticky se dají spustit přes `make test` (viz `tests/`).

## Interpreti (1–4)

| č. | Situace | Výsledek |
|---|---|---|
| 1 | Přidání interpreta | přidán, je ve výpisu |
| 2 | Stejný název (`kabat` / `Kabat`) | „Zaznam se stejnym nazvem uz existuje.“ |
| 3 | Hledání existujícího | zobrazí se správný řádek |
| 4 | Hledání neexistujícího | „Interpret nebyl nalezen.“ |

## Program (5–8, 15)

| č. | Situace | Výsledek |
|---|---|---|
| 5 | Vystoupení existujícího interpreta | přidáno |
| 6 | Neexistující interpret | „Interpret 'Nikdo' nebyl nalezen.“ |
| 7 | Stejná scéna, překrývající se čas | „Scena je v tuto dobu obsazena.“ |
| 8 | Konec před začátkem (22:00–21:00) | „Chybny den nebo cas“ |
| 15 | Výpis programu | seřazeno podle dne a času, i když bylo vystoupení přidáno později |

```
  Den          Cas  Scena           Interpret
Den 1  18:00-19:00  Mala            Prago Union
Den 1  20:00-21:00  Hlavni          Kabat
```

## Vstupenky (9–12)

| č. | Situace | Výsledek |
|---|---|---|
| 9 | Prodej 50 z 100 | zapsáno |
| 10 | Prodej 60 při 50 volných | „Prekrocena kapacita festivalu.“ |
| 11 | Záporný počet (−5) | „Neplatny udaj.“ |
| 12 | Text místo čísla (`abc`) | „Neplatny ciselny udaj.“, program se zeptá znovu |

## Ukládání a ukončení (13, 14, 16)

| č. | Situace | Výsledek |
|---|---|---|
| 13 | Uložení | „Data ulozena.“, vznikl `festival.txt` |
| 14 | Načtení po novém spuštění | stejný festival, interpreti, program, kapacita 100, prodáno 53 |
| 16 | Ukončení | po uložení rovnou konec, při neuložených změnách dotaz na uložení |

## Další případy

| Situace | Výsledek |
|---|---|
| Název se znakem `;` nebo prázdný | odmítnuto, zadá se znovu |
| Den mimo rozsah festivalu | odmítnuto |
| Čas `25:00`, `12:60`, `ab` | odmítnuto |
| Stejný interpret na dvou scénách ve stejný čas | „Interpret v tuto dobu uz vystupuje.“ |
| Kapacita nižší než prodáno | odmítnuto |
| Poškozený `festival.txt` | původní soubor se uloží jako `festival.txt.bak`, založí se nový festival |
| Chybějící `festival.txt` | založí se nový festival |
| Vadné řádky v souboru | přeskočí se s varováním a číslem řádku, zbytek se načte |
