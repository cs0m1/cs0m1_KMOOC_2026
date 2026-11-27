# Számonkérő aktivitás: sütik (Cookies_t, CookiesArray)

K-MOOC, *A szerszámosláda: feladatok tárháza*, gyakorlati számonkérés.
Feladatlap: `02_szerszamoslada_gyakorlat/01_Általános tudnivalók/7_Számonkérő aktivitás.pdf`.

## A feladat röviden

1. **Struktúra:** `Cookies_t` süti: név (legtöbb 25 karakter, lehet benne szóköz), kalória (pozitív egész),
   típus (`enum Type {EDES, SOS}`). Függvények: `getTypeDescription`, `readCookiesDetails`, `printCookiesDetails`.
   A `main`: egy sütit billentyűzetről olvas, egy másikat deklaráláskor inicializál, kiírja a nagyobb kalóriájú nevét.
2. **Tömb:** `CookiesArray` a megadott 10 függvénnyel. A `main`: 6 kapacitású tömb, sütik állományból
   (édes → `insertFirst`, sós → `insertLast`), tömb kiírása, a `p` pozíción levő süti kiírása (`p` billentyűzetről),
   szerepel-e a „Kinder Bueno”, memória felszabadítása.

## Fájlok

| Fájl | Tartalom |
|---|---|
| `constants.h` | a kurzus `constants.h`-ja (hibakódok, üzenetek) + `EMPTY/FULL/INVALID_POSITION` üzenetek, `INPUT_ERROR_CODE`, a bemeneti fájl neve |
| `cookies.h` / `cookies.c` | `Cookies_t`, `enum Type`, a süti műveletei (+ `readCookiesDetailsFromFile` segédfüggvény) |
| `cookies_array.h` / `cookies_array.c` | `CookiesArray` és a 10 tömbművelet |
| `main.c` | az 1. és 2. rész főprogramja |
| `cookies.txt` | 7 süti (4 édes, 3 sós); a 7. már nem fér el |
| `input.txt` | a billentyűzetes bemenet a `make run`-hoz (1 süti + `p`) |
| `Makefile` | `make`, `make run`, `make clean` |

**Bemeneti formátum** (billentyűzet és `cookies.txt` ugyanaz): soronként egy mező, név / kalória / típus.
A név az egész sor (így a szóközös nevek is jók), a típus `EDES`/`SOS` (kis-nagybetű mindegy) vagy `0`/`1`.
A rekordok közti üres sorokat a program átugorja. A 25 karakternél hosszabb nevet levágja, figyelmeztet.
Billentyűzetről hibás kalóriánál/típusnál újra kér, a bemenet váratlan vége esetén `INPUT_ERROR_CODE`-dal kilép.
Állományban a hibás rekordot üzenettel kihagyja.

## Pontozás → hol van megoldva

| Pontozott elem | Pont | Hol |
|---|---|---|
| Struktúra (`Cookies_t`, `enum Type`) | 1 | `cookies.h` |
| `getTypeDescription` | 0.5 | `cookies.c:getTypeDescription` (switch, `default: "UNDEFINED"`) |
| `readCookiesDetails` | 0.5 | `cookies.c:readCookiesDetails` (soronkénti olvasás `fgets`-szel, ellenőrzéssel) |
| `printCookiesDetails` | 0.5 | `cookies.c:printCookiesDetails` |
| Egy süti billentyűzetről + egy deklaráláskor inicializálva | 1 | `main.c:main` (`readCookiesDetails(&first)`, `Cookies_t second = {...}`) |
| A nagyobb kalóriájú neve | 1 | `main.c:main` (egyenlőség esetén mindkettő) |
| `createArray` | 0.15 | `cookies_array.c:createArray` (`calloc` + ellenőrzés, hiba esetén `exit`) |
| `printArray` | 0.15 | `cookies_array.c:printArray` (üres tömbre üzenet) |
| `isFull` | 0.15 | `cookies_array.c:isFull` |
| `isEmpty` | 0.15 | `cookies_array.c:isEmpty` |
| `getItemAt` | 0.15 | `cookies_array.c:getItemAt` (rossz pozíció / üres tömb: üzenet + érvénytelen süti, `calories == -1`) |
| `insertFirst` | 0.15 | `cookies_array.c:insertFirst` (elemek jobbra csúsztatása; tele tömbre üzenet) |
| `insertLast` | 0.15 | `cookies_array.c:insertLast` (tele tömbre üzenet) |
| `search` | 0.15 | `cookies_array.c:search`: **név szerint** (`strcmp`, kis-nagybetű érzékeny), az első találat pozíciója vagy -1 |
| `update` | 0.15 | `cookies_array.c:update` (pozíció ellenőrzés, `bool` visszatérés) |
| `deallocateArray` | 0.15 | `cookies_array.c:deallocateArray` (`free`, `NULL`, méretek nullázása) |
| 6 kapacitású tömb | 0.5 | `main.c:main` (`createArray(6, &cookies)`) |
| Állományból: édes → elejére, sós → végére | 0.5 | `main.c:main` (`fopen` ellenőrzés, `readCookiesDetailsFromFile`, `fclose`) |
| A tömb kiírása | 0.5 | `main.c:main` → `printArray` |
| A `p` pozíción levő süti függvénnyel | 0.5 | `main.c:main` → `getItemAt` (`scanf` visszatérési érték ellenőrizve) |
| Szerepel-e Kinder Bueno? | 0.5 | `main.c:main` → `search` egy `{"Kinder Bueno", 0, EDES}` kulccsal |
| Memória felszabadítása | 0.5 | `main.c:main` → `deallocateArray` (a hibaágakon is) |
| Hivatalból | 1 | |
| Hiányzó felszabadítás / ellenőrzés / bezárás | −0.10 / db | mind megvan: 1 foglalás → 1 `free` minden ágon, `calloc` és `fopen` ellenőrizve, `fclose` a beolvasás után |

A `main` végén van egy rövid, nem pontozott extra: `update` a Kinder Bueno pozíciójára (122 → 117 kcal), majd egy
érvénytelen pozícióra (`size`), hogy látszódjon a pozíció-ellenőrzés.

## Fordítás, futtatás

```sh
make          # gcc -std=c11 -Wall -Wextra -pedantic, 0 figyelmeztetés
make run      # ./cookies < input.txt
make clean
```

A program a billentyűzetről (stdin) olvas; a `make run` csak átirányítja rá az `input.txt`-t, hogy a futás
megismételhető legyen. Kézzel: `./cookies`, majd beírod a sütit (3 sor) és a pozíciót. A program a `cookies.txt`-t
az aktuális könyvtárban keresi.

Az `input.txt`: `Zabpelyhes keksz` / `420` / `EDES` / `3`.

### A `make run` kimenete

A beolvasás sorrendje (`I` = insertFirst, `L` = insertLast): Kinder Bueno I → `[KB]`, Sajtos pogacsa L →
`[KB, SP]`, Csokis keksz I → `[CK, KB, SP]`, Sos perec L → `[CK, KB, SP, Perec]`, Mezes puszedli I →
`[MP, CK, KB, SP, Perec]`, Fokhagymas kenyerchips L → `[MP, CK, KB, SP, Perec, FK]`, Linzer: **tele**, nem fér el.
Így a Kinder Bueno a 2., a 3. pozíción a Sajtos pogacsa van. (A kérdések a sorok, mert a bemenet nem visszhangzik.)

```text
$ make run
./cookies < input.txt
=== 1. rész: két süti ===
Süti neve (max. 25 karakter): Kalóriatartalom (pozitív egész): Típus (EDES/SOS vagy 0/1): 
Zabpelyhes keksz:
	- Kalória: 420 kcal
	- Típus: EDES
Mogyoros szelet:
	- Kalória: 530 kcal
	- Típus: EDES
Nagyobb kalóriatartalmú: Mogyoros szelet

=== 2. rész: CookiesArray ===
The array is full, cannot insert: Linzer
A tömb elemei (6/6):
[0] Mezes puszedli:
	- Kalória: 395 kcal
	- Típus: EDES
[1] Csokis keksz:
	- Kalória: 480 kcal
	- Típus: EDES
[2] Kinder Bueno:
	- Kalória: 122 kcal
	- Típus: EDES
[3] Sajtos pogacsa:
	- Kalória: 310 kcal
	- Típus: SOS
[4] Sos perec:
	- Kalória: 380 kcal
	- Típus: SOS
[5] Fokhagymas kenyerchips:
	- Kalória: 450 kcal
	- Típus: SOS

Pozíció (0..5): 
A(z) 3. pozíción levő süti: Sajtos pogacsa:
	- Kalória: 310 kcal
	- Típus: SOS

A Kinder Bueno szerepel a tömbben, pozíció: 2
Frissítve: Kinder Bueno:
	- Kalória: 117 kcal
	- Típus: EDES
Invalid position: 6 (helyes: 0..5)
(update a 6. pozícióra elutasítva, ahogy kell)
```

## Mire figyelj (itt lehet pontot veszíteni)

- **`malloc`/`calloc` és `fopen` eredményét mindig ellenőrizd**, hibánál üzenet + `exit(KÓD)` a `constants.h`-ból. Mindegyik hiány −0.10.
- **`fclose`** a beolvasás után, és **`deallocateArray`** a program végén, a korai kilépési ágakon is, ahol a tömb már létezik.
- **Szóközös név:** `scanf("%s")` csak az első szóig olvas. Az egész sort kell beolvasni (`fgets`, vagy `scanf(" %25[^\n]")`), és a 25 karakteres korlátot is tartsd be (`char name[26]` a `'\0'` miatt).
- **`scanf("%d")` után a sorvége a bufferben marad**, a következő sorolvasás üres sort kapna. Itt minden mező soronként, `fgets`-szel megy, és az üres sorokat átugorja.
- **`insertFirst`** hátulról előre csúsztasson (`i = size; i > 0; --i`), különben felülírod az elemeket. A beszúrás előtt nézd meg az `isFull`-t.
- **`getItemAt`/`update`**: a pozíció `0..size-1` (nem `capacity`!). Üres tömböt és rossz pozíciót is kezelj.
- **`search`**: struktúrát nem lehet `==`-vel összehasonlítani; a nevet `strcmp`-vel kell. Mondd meg, mi szerint hasonlítasz.
- A kurzus mintakódja `freopen("CON", ...)`-t használ, ez csak Windows-on működik. Itt `fopen`/`fclose` van, ez mindenhol jó.
- A hibaüzenetet `printf("%s", MSG)` alakban írd ki, ne `printf(MSG)`-ként (format-string figyelmeztetés).
