#!/bin/sh
# Spusti vsechny testy z tests/pripady a porovna vystup programu s ocekavanym.
#
# Kazdy pripad NAZEV ma:
#   NAZEV.vstup       co uzivatel zadava (posle se na stdin)
#   NAZEV.ocekavano   co ma program vypsat
#   NAZEV.data        (nepovinne) festival.txt, ktery existuje pred spustenim
#   NAZEV.soubor      (nepovinne) jak ma vypadat festival.txt po skonceni
#   NAZEV.bak         (nepovinne) jak ma vypadat festival.txt.bak po skonceni
# Popisy pripadu jsou v pripady/popis.txt.
#
# Pouziti:  make test
#           sh tests/run.sh [program]    (vychozi program je ./festival)

PROGRAM=${1:-./festival}
PROGRAM=$(cd "$(dirname "$PROGRAM")" && pwd)/$(basename "$PROGRAM")
PRIPADY=$(cd "$(dirname "$0")/pripady" && pwd)

if [ ! -x "$PROGRAM" ] && [ ! -x "$PROGRAM.exe" ]; then
    echo "Program $PROGRAM neexistuje, nejdriv spustte make."
    exit 1
fi

prosly=0
selhaly=0

# porovna dva soubory bez ohledu na konce radku (\r\n vs \n)
stejne() {
    [ -f "$2" ] && diff --strip-trailing-cr "$1" "$2" > /dev/null
}

for vstup in "$PRIPADY"/*.vstup; do
    nazev=$(basename "$vstup" .vstup)
    popis=$(grep "^$nazev|" "$PRIPADY/popis.txt" | cut -d'|' -f2)
    adresar=$(mktemp -d)

    echo "$nazev  $popis"
    if [ -f "$PRIPADY/$nazev.data" ]; then
        echo "  soubor:  $(grep -c '' "$PRIPADY/$nazev.data") radku v festival.txt"
        cp "$PRIPADY/$nazev.data" "$adresar/festival.txt"
    fi
    # zadavane hodnoty na jeden radek, prazdny radek jako (Enter)
    echo "  zadava:  $(awk '{ printf "%s%s", (NR > 1 ? " | " : ""), ($0 == "" ? "(Enter)" : $0) }' "$vstup")"

    (cd "$adresar" && "$PROGRAM" < "$vstup" > vystup.txt 2>&1)

    chyba=""
    stejne "$PRIPADY/$nazev.ocekavano" "$adresar/vystup.txt" || chyba="vystup"
    if [ -f "$PRIPADY/$nazev.soubor" ]; then
        stejne "$PRIPADY/$nazev.soubor" "$adresar/festival.txt" || chyba="$chyba festival.txt"
    fi
    if [ -f "$PRIPADY/$nazev.bak" ]; then
        stejne "$PRIPADY/$nazev.bak" "$adresar/festival.txt.bak" || chyba="$chyba festival.txt.bak"
    fi

    if [ -z "$chyba" ]; then
        echo "  ✓ proslo"
        prosly=$((prosly + 1))
    else
        echo "  ✗ neproslo, lisi se: ${chyba# }"
        diff --strip-trailing-cr "$PRIPADY/$nazev.ocekavano" "$adresar/vystup.txt" | head -10 | sed 's/^/      /'
        selhaly=$((selhaly + 1))
    fi
    echo
    rm -rf "$adresar"
done

echo "Proslo $prosly, neproslo $selhaly."
[ "$selhaly" -eq 0 ]
