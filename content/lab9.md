# Laboratorium 9 — Zarządzanie wersjami oprogramowania

Ćwiczenie poświęcone jest pracy zespołowej z systemem **Git**. W parach będziecie rozwijać program rozwiązujący układy równań liniowych metodą **eliminacji Gaussa i podstawienia wstecznego**, a jednocześnie ćwiczyć tworzenie commitów, synchronizację repozytoriów, pracę na gałęziach i rozwiązywanie konfliktów.

**Ćwiczenie wykonywane jest w zespołach dwuosobowych.** W kolejnych fazach osoby w zespole oznaczamy jako **student A** i **student B**.

## 1. Materiały i przygotowanie

- **[Pobierz kod startowy — lmp9.zip](downloads/lab9/lmp9.zip)**
- [Instrukcja ćwiczenia — Git (PDF)](downloads/lab9/git_cwiczenie.pdf)
- [Git — podstawowe pojęcia i komendy (PDF)](downloads/lab9/git.pdf)
- [Eliminacja Gaussa — przykład obliczeniowy (PDF)](downloads/lab9/eliminacja_gaussa_przyklad.pdf)

Po rozpakowaniu archiwum przejdź do katalogu `lmp9`:

```bash
unzip lmp9.zip
cd lmp9
make
make test
```

Archiwum zawiera następujące elementy:

| Plik lub katalog | Zawartość |
|---|---|
| `src/main.c` | Wczytanie danych, wywołanie algorytmu i wypisanie wyniku. |
| `src/mat_io.c`, `src/mat_io.h` | Odczyt i wypisywanie macierzy oraz przydzielanie i zwalnianie pamięci. |
| `src/gauss.c`, `src/gauss.h` | Eliminacja Gaussa — **implementacja do uzupełnienia**. |
| `src/backsubst.c`, `src/backsubst.h` | Podstawienie wsteczne — **implementacja do uzupełnienia**. |
| `Makefile` | Kompilacja i uruchamianie testu. |
| `dane/A`, `dane/b` | Przykładowa macierz i wektor prawej strony. |
| `bin/` | Katalog na program wykonywalny. |

Po kompilacji przykładowe uruchomienie programu wygląda tak:

```bash
./bin/gauss dane/A dane/b
```

**Uwaga:** na początku program jest tylko szkieletem — kompiluje się, lecz funkcje `eliminate()` i `backsubst()` nie realizują jeszcze właściwych obliczeń.

### Przypomnienie: co liczy program?

Rozwiązujemy układ równań liniowych zapisany jako **Ax = b**, gdzie `A` jest macierzą współczynników, `b` wektorem znanych wartości, a `x` wektorem niewiadomych. Eliminacja Gaussa sprowadza macierz do postaci górnotrójkątnej; podstawienie wsteczne pozwala następnie obliczyć kolejne niewiadome, zaczynając od ostatniej.

Jeżeli element na przekątnej, przez który trzeba dzielić, jest zerem, przydatny bywa **wybór elementu głównego**: zamiana wierszy tak, aby w bieżącej kolumnie wybrać odpowiedni niezerowy element. Szczegółowy przykład znajduje się w dołączonym PDF-ie.

## 2. Faza I — repozytorium i pierwszy commit

**Student A** rozpakowuje kod, wchodzi do katalogu `lmp9`, tworzy lokalne repozytorium i dodaje pliki projektu:

```bash
git init
git add Makefile src dane
git status
git commit -m "Dodanie szkieletu projektu"
git branch -M main
```

**Student B** tworzy repozytorium zdalne dostępne dla obu osób w zespole.

**Student A** łączy lokalne repozytorium ze zdalnym i publikuje pierwszy commit:

```bash
git remote add origin ADRES_REPOZYTORIUM
git push -u origin main
```

**Student B** klonuje repozytorium na swój komputer:

```bash
git clone ADRES_REPOZYTORIUM
cd lmp9
```

Od tego momentu obie osoby pracują nad tym samym projektem. Zadbajcie o sensowne opisy zmian w kolejnych commitach.

## 3. Faza II — podział implementacji

W pierwszej wersji zaimplementujcie rozwiązanie **bez wyboru elementu głównego**:

- **Student B** implementuje eliminację Gaussa w `src/gauss.c` (funkcja `eliminate()`).
- **Student A** implementuje podstawienie wsteczne w `src/backsubst.c` (funkcja `backsubst()`).

Zgodnie z kolejnością pracy zespołu **student B** jako pierwszy zatwierdza i publikuje swoją zmianę:

```bash
git add src/gauss.c
git commit -m "Implementacja eliminacji Gaussa"
git push origin main
```

Następnie **student A** pobiera te zmiany, zatwierdza swoją implementację i publikuje wynik:

```bash
git pull origin main
git add src/backsubst.c
git commit -m "Implementacja podstawienia wstecznego"
git push origin main
```

Na koniec **student B** aktualizuje lokalne repozytorium:

```bash
git pull origin main
```

Sprawdźcie, czy projekt się kompiluje, i przetestujcie działanie programu.

## 4. Faza III — gałęzie i konflikt przy scalaniu

Teraz obie osoby **niezależnie** rozszerzają eliminację Gaussa o **wybór elementu głównego**.

**Student A** tworzy własną gałąź:

```bash
git switch -c diag_elem1
```

**Student B** robi to samo, ale na osobnej gałęzi:

```bash
git switch -c diag_elem2
```

Każda osoba modyfikuje `src/gauss.c` i zapisuje pracę w swojej gałęzi:

```bash
git add src/gauss.c
git commit -m "Dodanie wyboru elementu glownego"
```

Następnie należy scalić zmiany z gałęzią `main`. **Student A** rozpoczyna:

```bash
git switch main
git pull origin main
git merge diag_elem1
git push origin main
```

**Student B** również przełącza się na `main`, pobiera opublikowane zmiany i scala swoją gałąź:

```bash
git switch main
git pull origin main
git merge diag_elem2
```

Jeśli Git zgłosi konflikt, otwórzcie wskazany plik. Znaczniki `<<<<<<<`, `=======` i `>>>>>>>` pokazują fragmenty, których nie udało się połączyć automatycznie. Ustalcie wspólną, poprawną wersję kodu i usuńcie znaczniki. Następnie zakończcie scalanie:

```bash
git add src/gauss.c
git commit
```

Jeśli scalanie zakończyło się bez konfliktu, dodatkowy `git commit` nie jest potrzebny. Na końcu opublikujcie uzgodnioną wersję:

```bash
git push origin main
```

## 5. Faza IV — testowanie

Dodajcie kolejne zestawy danych wejściowych i rozszerzcie cel `test` w **Makefile**, tak aby można było uruchamiać testy programu poleceniem:

```bash
make test
```

Warto przetestować także układ wymagający zamiany wierszy — przykładowy przypadek pokazano w materiale o eliminacji Gaussa.

Zatwierdźcie pliki testowe i zmiany w `Makefile` w repozytorium. Na koniec sprawdźcie historię wspólnej pracy:

```bash
git status
git log --oneline --graph --all
```

## 6. Przydatne polecenia Git

| Polecenie | Znaczenie |
|---|---|
| `git status` | Pokazuje stan repozytorium i plików. |
| `git diff` | Wyświetla niezapisane w commicie zmiany. |
| `git add PLIK` | Dodaje wybrane zmiany do następnego commita. |
| `git commit -m "opis"` | Zapisuje commit w lokalnym repozytorium. |
| `git pull origin main` | Pobiera zmiany i próbuje je scalić z lokalną gałęzią. |
| `git push origin main` | Wysyła commity do repozytorium zdalnego. |
| `git switch -c NAZWA` | Tworzy nową gałąź i przełącza się na nią. |
| `git switch main` | Przełącza się na gałąź `main`. |
| `git merge NAZWA` | Scala wskazaną gałąź do bieżącej. |
| `git log --oneline --graph --all` | Pokazuje historię commitów i gałęzi. |

## 7. Kod startowy

Poniżej znajduje się kod z paczki. Można go także [pobrać w całości jako ZIP](downloads/lab9/lmp9.zip).

### `src/main.c`

[Pobierz plik](downloads/lab9/src/main.c)

```c
#include "gauss.h"
#include "backsubst.h"
#include "mat_io.h"
#include <stdlib.h>
#include <stdio.h>


int main(int argc, char ** argv) {
	int res;
	Matrix * A = readFromFile(argv[1]);
	Matrix * b = readFromFile(argv[2]);
	Matrix * x;

	if (A == NULL) return -1;
	if (b == NULL) return -2;
	printToScreen(A);
	printToScreen(b);

	res = eliminate(A,b);
	x = createMatrix(b->r, 1);
	if (x != NULL) {
		res = backsubst(x,A,b);

		printToScreen(x);
	  freeMatrix(x);
	} else {
					fprintf(stderr,"Błąd! Nie mogłem utworzyć wektora wynikowego x.\n");
	}

	freeMatrix(A);
	freeMatrix(b);

	return 0;
}
```

### `src/gauss.h`

[Pobierz plik](downloads/lab9/src/gauss.h)

```c
#ifndef _GAUSS_H
#define _GAUSS_H

#include "mat_io.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b);

#endif
```

### `src/gauss.c`

[Pobierz plik](downloads/lab9/src/gauss.c)

```c
#include "gauss.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
    /**
  	 * Tutaj należy umieścić właściwą implemntację.
		 */

		return 0;
}
```

### `src/backsubst.h`

[Pobierz plik](downloads/lab9/src/backsubst.h)

```c
#ifndef _BACKSUBST_H
#define _BACKSUBST_H

#include "mat_io.h"

/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b);

#endif
```

### `src/backsubst.c`

[Pobierz plik](downloads/lab9/src/backsubst.c)

```c
#include "backsubst.h"
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {
				/**
				 * Tutaj należy umieścić właściwą implemntację.
				 */

				/* To ponizej jest przepisaniem b do x. Nalezy to poprawic! */

				int i;
				for (i =0; i < x->r; i++) {
								x->data[i][0] = b->data[i][0];
				}

				return 0;
}
```

### `src/mat_io.h`

[Pobierz plik](downloads/lab9/src/mat_io.h)

```c
#ifndef _MAT_IO_H
#define _MAT_IO_H

typedef struct _Matrix {
				int r,c;
				double **data;
} Matrix;

/**
 * Zwraca 0 - udalo sie wczytac
 * Zwraca 1 - podczas wczytywania wystapil blad
 */
Matrix * readFromFile(char * fname);
void printToScreen(Matrix *mat);

Matrix * createMatrix(int r, int c);
void freeMatrix(Matrix *mat);

#endif
```

### `src/mat_io.c`

[Pobierz plik](downloads/lab9/src/mat_io.c)

```c
#include "mat_io.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Zwraca <> NULL - udalo sie wczytac
 * Zwraca == NULL - podczas wczytywania wystapil blad
 */
Matrix * readFromFile(char * fname) {
				int r,c;
				int ir, ic;
				FILE * fin =  fopen(fname,"r");
				Matrix * mat = NULL;

				if (fin != NULL) {
					fscanf(fin,"%d %d",&r,&c);
					mat = createMatrix(r,c);
					if (mat != NULL) {
						for (ir = 0; ir < r; ir++) 
							for (ic = 0; ic < c; ic++)
								fscanf(fin, "%lf",&(mat->data[ir][ic]));
					} else {
								fprintf(stderr,"Wystąpił problem podczas tworzenia macierzy o rozmiarach %d x %d dla danych z pliku: %s\n", r, c, fname);
					}

					fclose(fin);
				} else {
								fprintf(stderr,"Nie mogę otworzyć pliku o nazwie: %s\n", fname);
				}

				return mat;
}

void printToScreen(Matrix *mat) {
	int i,j;
	printf("[ \n");
	for (i = 0; i<mat->r; i++) {
		printf("  ");
		for (j = 0; j < mat->c; j++) {
			printf("%f ", mat->data[i][j]);
		}
		printf("; \n");
	}
	printf("]\n");
}

Matrix * createMatrix(int r, int c) {
		int i;
		Matrix * mat = (Matrix*) malloc(sizeof(Matrix));
		if (mat != NULL) {
			mat->r = r;
			mat->c = c;
			mat->data = (double**) malloc(sizeof(double*) * r);
			for (i=0; i < r; i++) {
					mat->data[i] = (double*) malloc(sizeof(double) * c);
			}
		}

		return mat;
}

void freeMatrix(Matrix * mat) {
  int i;
	for (i=0;i < mat->r; i++)
		free(mat->data[i]);
	free(mat->data);
	free(mat);
}
```

### `Makefile`

```makefile
all:
	gcc -Wall --pedantic src/*.c -o bin/gauss

test: all
	bin/gauss dane/A dane/b
```

### `dane/A`

```text
2 2
1.0 2.0 3.1 4.125
```

### `dane/b`

```text
2 1
10.0 -10.0 
```

