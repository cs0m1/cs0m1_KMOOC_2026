# Rendelő gyakorlat: betegek kiszolgálása sorral

Egy rendelőbe érkező betegeket kell kiszolgálni egy **körkörös tömbös sorral** (`MedicalCenter`: `front`, `rear`,
`capacity`). A betegek érkezési sorrendben kerülnek a sorba (`enqueue`), és ugyanabban a sorrendben látja el őket
az orvos (`dequeue`). A `Patient_t` struktúrához a diákos (STRUCT) gyakorlat mintájára kellett megírni az alap
műveleteket, a `main.c` pedig az összes függvényt teszteli, a tele és üres sor esetét is.

## Fájlok

| Fájl | Tartalom |
|---|---|
| `constants.h` | hibakódok és üzenetek (a bevezető gyakorlatból, bővítve: `FULL_MESSAGE`, `EMPTY_MESSAGE`, `FILE_READING_ERROR_*`, `CONSOLE`) |
| `patient.h` / `patient.c` | `Patient_t`, `Date_t`, `enum Disease` és a műveletek: beolvasás, kiírás, foglalás/felszabadítás, keresés TAJ-szám alapján, darabszám betegség szerint, rendezés név és életkor szerint |
| `medical_center.h` / `medical_center.c` | a lapban megadott sor (`createMedicalCenter`, `destroyMedicalCenter`, `isFull`, `isEmpty`, `enqueue`, `dequeue`, `display`, `findPatient`), apró javításokkal |
| `main.c` | teszt és szimuláció: üres rendelő, egy „nap” (3 hely, körönként 2 érkező és 1 ellátott beteg), keresés körbefordult sorban, páciens-műveletek |
| `patients.txt` | bemenet: első sor a betegek száma, utána betegenként név / TAJ-szám / `év hónap nap` / betegség kódja (0–10) |
| `Makefile` | `make`, `make run`, `make clean` |

## Fordítás, futtatás

```
make          # gcc -std=c11 -Wall -Wextra -pedantic, 0 figyelmeztetés
make run      # ./rendelo patients.txt
./rendelo CON < patients.txt   # "CON" = konzolról (stdin) olvas
make clean    # binárisok, .o és a generált patients_by_age.txt törlése
```

## `make run` kimenete

```
./rendelo patients.txt
=== 1. 7 patients read from patients.txt ===
Kovács Anna:
	- CNP: 038416723
	- Date of birth: 1985/03/12
	- Disease: INFLUENZA
Nagy Péter:
	- CNP: 045129876
	- Date of birth: 1972/11/05
	- Disease: HYPERTENSION
Szabó Eszter:
	- CNP: 052347611
	- Date of birth: 1999/07/23
	- Disease: ASTHMA
Tóth Gábor:
	- CNP: 061238845
	- Date of birth: 1964/01/30
	- Disease: DIABETES
Horváth Lilla:
	- CNP: 073451290
	- Date of birth: 2003/09/02
	- Disease: ALLERGIES
Varga Bence:
	- CNP: 081927364
	- Date of birth: 1990/05/17
	- Disease: MIGRAINES
Kiss Margit:
	- CNP: 096374512
	- Date of birth: 1958/12/08
	- Disease: HYPERTENSION

=== 2. Empty medical center (capacity 3) ===
isEmpty: true, isFull: false
display(): There are no patients in the medical center
dequeue(): There are no patients in the medical center
findPatient(): There are no patients in the medical center
-> -1

=== 3. Simulation: capacity 3, 2 arrivals and 1 service per round ===
Round 1
  arrives: Kovács Anna
  arrives: Nagy Péter
  queue [front=0, rear=1]: Kovács Anna@0 Nagy Péter@1
  served:  Kovács Anna (INFLUENZA)
Round 2
  arrives: Szabó Eszter
  arrives: Tóth Gábor
  queue [front=1, rear=0]: Nagy Péter@1 Szabó Eszter@2 Tóth Gábor@0  (FULL)
The patients are:
Nagy Péter:
	- CNP: 045129876
	- Date of birth: 1972/11/05
	- Disease: HYPERTENSION
Szabó Eszter:
	- CNP: 052347611
	- Date of birth: 1999/07/23
	- Disease: ASTHMA
Tóth Gábor:
	- CNP: 061238845
	- Date of birth: 1964/01/30
	- Disease: DIABETES

  served:  Nagy Péter (HYPERTENSION)
Round 3
  arrives: Horváth Lilla
  arrives: Varga Bence -> The medical center is full, the patient has to wait
  Varga Bence waits outside until the next round
  queue [front=2, rear=1]: Szabó Eszter@2 Tóth Gábor@0 Horváth Lilla@1  (FULL)
  served:  Szabó Eszter (ASTHMA)
Round 4
  arrives: Varga Bence
  arrives: Kiss Margit -> The medical center is full, the patient has to wait
  Kiss Margit waits outside until the next round
  queue [front=0, rear=2]: Tóth Gábor@0 Horváth Lilla@1 Varga Bence@2  (FULL)
  served:  Tóth Gábor (DIABETES)
Round 5
  arrives: Kiss Margit
  queue [front=1, rear=0]: Horváth Lilla@1 Varga Bence@2 Kiss Margit@0  (FULL)
  served:  Horváth Lilla (ALLERGIES)
Round 6
  queue [front=2, rear=0]: Varga Bence@2 Kiss Margit@0
  served:  Varga Bence (MIGRAINES)
Round 7
  queue [front=0, rear=0]: Kiss Margit@0
  served:  Kiss Margit (HYPERTENSION)
  queue [front=-1, rear=-1]: (empty)
display(): There are no patients in the medical center

=== 4. findPatient in a wrapped queue ===
  queue [front=2, rear=1]: Szabó Eszter@2 Tóth Gábor@0 Horváth Lilla@1  (FULL)
findPatient(073451290, Horváth Lilla) -> 1
findPatient(052347611, Szabó Eszter) -> 2
findPatient(038416723, Kovács Anna) -> -1
  queue [front=1, rear=1]: Horváth Lilla@1
findPatient(073451290, Horváth Lilla) -> 1   (single patient)

=== 5. Patient operations ===
Patients by disease: INFLUENZA=1 DIABETES=1 HYPERTENSION=2 ASTHMA=1 MIGRAINES=1 ALLERGIES=1
findPatientByCNP(061238845): Tóth Gábor:
	- CNP: 061238845
	- Date of birth: 1964/01/30
	- Disease: DIABETES
findPatientByCNP(000000000): not found
Sorted by name: Horváth Lilla; Kiss Margit; Kovács Anna; Nagy Péter; Szabó Eszter; Tóth Gábor; Varga Bence;
Sorted by age (oldest first): Kiss Margit; Tóth Gábor; Nagy Péter; Kovács Anna; Varga Bence; Szabó Eszter; Horváth Lilla;
printAllPatients -> patients_by_age.txt written
```

## Mire figyelj

- **Tele sor feltétele körkörös tömbben:** `(front == 0 && rear == capacity-1) || rear == front-1`. A lapban a
  zárójel hiányzott (a jelentés ugyanaz, de `-Wall` figyelmeztet), a 2. és 4. körben mindkét eset előfordul.
- **`findPatient` hibája a lapban:** az utolsó (`rear`) elem vizsgálata az `if (i != rear)` ágon belül volt, így egyelemű
  sorban sosem találta meg a beteget. Itt kívülre került (4. teszt, „single patient”).
- **`dequeue` üres sorból:** a lapban `patients[-1]`-et olvasná ki. Itt először `isEmpty` ellenőrzés jön, `EMPTY_MESSAGE`
  és üres `Patient_t` a visszatérési érték.
- **`"CON"` Linuxon:** a `freopen("CON", ...)` egy `CON` nevű fájlt nyitna, ezért itt `strcmp(input, "CON") == 0`
  esetén `stdin`/`stdout` a forrás, különben `fopen` + ellenőrzés + `fclose`.
- **Memória:** minden `malloc`/`calloc` és `fopen` ellenőrizve, hiba esetén üzenet és `exit(<kód>)`. Minden
  `createMedicalCenter` párja egy `destroyMedicalCenter`, a beolvasott tömböt a `deallocateMemoryForPatients` szabadítja fel.
