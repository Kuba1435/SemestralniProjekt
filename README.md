# Správa hudebního festivalu

Semestrálka v C, konzolový program na správu festivalu (interpreti, program, vstupenky). Data se ukládají do festival.txt.

## Překlad a spuštění

V adresáři projektu spusťte:

```
make
./festival
```

Bez `make`:

```
gcc -std=c99 -Wall -Wextra -Iinclude -o festival src/*.c
```

## Testy

Automatické testy scénářů 1–16 ze zadání a dalších chybových případů.

**Windows:** dvojklik na `test.bat`, nebo v terminálu `test.bat` (v PowerShellu `.\test.bat`). Program se sám přeloží (přes gcc, nebo překladač z Visual Studia) a testy se spustí. Je potřeba mít nainstalovaný Git for Windows.

**Linux / macOS:**

```
make test
```

U každého testu se vypíše, co testuje a co se zadává, a jestli prošel (✓) nebo ne (✗). Na konci je součet.

## Jak program používat

- Při prvním spuštění se program zeptá na název festivalu, počet dní, scény a kapacitu.
- V hlavní nabídce i v podnabídkách se vybírá zadáním čísla a Enterem.
- **Interpreti:** přidat interpreta (název, žánr, země), vypsat všechny, hledat podle názvu nebo žánru, odstranit interpreta (i s jeho vystoupeními).
- **Program:** přidat scénu, přidat vystoupení (interpret, den, začátek a konec ve tvaru `HH:MM`, scéna), vypsat program seřazený podle dne a času, vypsat vystoupení jednoho interpreta, vypsat program jednoho dne.
- **Vstupenky:** nastavit kapacitu, prodat vstupenky, zobrazit prodané a zbývající.
- **Ulozit data:** uloží vše do `festival.txt`, při dalším spuštění se data načtou.
- **Konec:** při neuložených změnách se program zeptá, jestli je uložit.
- Při špatném údaji (text místo čísla, záporné číslo, duplicitní interpret, kolize vystoupení, přeprodej) program vypíše, co je špatně, a nechá údaj zadat znovu.
- Poškozený `festival.txt` se přesune do `festival.txt.bak` a založí se nový festival.

Architektura a formát souboru: [docs/ARCHITEKTURA.md](docs/ARCHITEKTURA.md), záznam testů 1–16: [docs/TESTY.md](docs/TESTY.md).

## Tým a role

| Člen | Role v týmu |
|---|---|
| Jakub Macura | A – Datové struktury, D – Testování |
| Filip Dvorský | B – Uživatelské rozhraní, D – Dokumentace |
| Bojdan Bogdan | C – Ukládání dat |

Tým pracoval ve třech. Čtvrtý přihlášený člen se do projektu nikdy nezapojil, jeho roli D (testování a dokumentace) jsme si rozdělili.

## Vývojový deník

Jakub Macura

**1. týden**
- Navrhl jsem strukturu projektu: datové typy ve `festival.h`, hlavičky všech modulů, kostry zdrojových souborů a `Makefile`.
- Do `docs/ARCHITEKTURA.md` jsem sepsal pravidla psaní kódu a formát souboru, aby mohl každý pracovat na svém modulu zvlášť.

**4. týden**
- Dopsal jsem hlavní menu v `menu.c` a prošli jsme testy ze zadání.
- Uklidil jsem kód a dokumentaci: zjednodušil jsem načítání souboru v `storage.c`, opravil vlastníky v hlavičkách a ke klíčovým funkcím dopsal komentáře.
- Testy ze zadání jsem převedl na automatické (`tests/`, spouští se `make test`, na Windows `test.bat`).
- Přidal jsem dvě volitelné funkce: výpis programu jednoho dne a odstranění interpreta i s jeho vystoupeními.

**Další úpravy**
- Při kontrole programu proti zadání jsem zjistil, že poškozený `festival.txt` program přepíše bez varování a že přerušené ukládání může zničit data. Opravil jsem to: poškozený soubor se teď přesune do `.bak` a ukládá se přes `.tmp`.
- Smazal jsem z `main.c` starý zakomentovaný testovací program.
- Sepsal jsem záznam testů do `docs/TESTY.md` a doplnil návod k používání do README.

Filip Dvorský

**2. týden**
- Napsal jsem čtení vstupu od uživatele (`input.c`): načítání textu, čísel, času a odpovědi ano/ne s kontrolou špatných údajů.
- Napsal jsem správu interpretů (`interpret.c`) a scén a vystoupení (`program.c`) včetně kontroly kolizí a řazení programu.
- Napsal jsem práci se vstupenkami (`vstupenky.c`).

Bojdan Bogdan

**3. týden**
- Napsal jsem ukládání a načítání dat do souboru `festival.txt` (`storage.c`): zápis záznamů `FESTIVAL`, `VSTUPENKY`, `SCENA`, `INTERPRET` a `VYSTOUPENI` (`storage_uloz`) včetně resetování příznaku změn (`f->zmeneno = 0`).
- V `storage_nacti` jsem implementoval čtení souboru po řádcích, dělení podle `;` (`rozdel_radek`), parsování čísel (`parsuj_int`), ověření a vkládání záznamů přes `scena_pridej`, `interpret_pridej` a `vystoupeni_pridej`, přeskakování poškozených či příliš dlouhých řádků s varováním a kontrolu povinného řádku `FESTIVAL`.
- Upravil jsem modul vstupenek (`vstupenky.c`): doplnil jsem kontrolu `NULL` ukazatele `Festival *f` u funkcí pro správu kapacity, prodeje a výpisu stavu a upravil hlavičku a formátování souboru (kontroly `NULL` byly později při úklidu kódu odstraněny).
