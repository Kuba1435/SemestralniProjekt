# Architektura

Interní pomůcka pro tým, jak je program poskládaný a čeho se držet. Změny v `festival.h`, v hlavičkách modulů a ve formátu souboru schvaluje Jakub.

## Data

Všechno je v jedné struktuře `Festival` (`include/festival.h`) a každá funkce dostane `Festival *f`.

- Interpreti a vystoupení jsou dynamická pole, scény jsou pevné pole (nejvýš 10).
- Vystoupení odkazuje na interpreta přes `id` a na scénu přes index v `f->sceny`.
- Čas se ukládá v minutách od půlnoci, 20:30 je 1230.
- Kolize je stejný den, překrývající se čas a k tomu stejná scéna nebo stejný interpret. Vystoupení, která na sebe navazují, kolizi nedělají.

## Pravidla

- Funkce, které mění data (`*_pridej`, `vstupenky_prodej`), nic nevypisují. Vrací `Vysledek` a hlášku vypíše menu.
- Vstup od uživatele se čte jen přes funkce z `input.h`.
- Po každé změně dat nastaví menu `f->zmeneno = 1`.
- Názvy česky bez diakritiky, s předponou podle modulu (`interpret_`, `vstupenky_`, `storage_`). Pomocné funkce jsou `static`.
- Kód se musí přeložit s `-Wall -Wextra` bez varování.

## Průběh programu

```mermaid
flowchart TD
    A([Start]) --> B[festival_init]
    B --> C{"storage_nacti == OK?"}
    C -- ano --> H[menu_hlavni]
    C -- ne --> D[festival_uvolni]
    D --> E{"soubor poškozený?"}
    E -- ano --> F["přesun do festival.txt.bak"]
    E -- ne --> G[menu_zalozeni_festivalu]
    F --> G
    G --> H
    H --> I{"neuložené změny?"}
    I -- ne --> M[festival_uvolni]
    I -- ano --> J{"uložit? a/n"}
    J -- ne --> M
    J -- ano --> K[storage_uloz]
    K --> M
    M --> N([Konec])
```

## Soubor festival.txt

Jeden záznam na řádek, pole oddělená `;`, na začátku typ záznamu:

```
FESTIVAL;Letni fest;3
VSTUPENKY;5000;1200
SCENA;Hlavni
INTERPRET;1;Kabat;rock;CZ
VYSTOUPENI;1;1;1;1200;1290;0
```

Vystoupení má pole `id;id_interpreta;den;zacatek;konec;scena`. Scény a interpreti se ukládají před vystoupeními, aby se při načítání dalo ověřit, že existují. Vadný řádek se přeskočí s varováním.
