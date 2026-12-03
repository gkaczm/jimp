# Laboratorium 8 — Funkcja jako podstawowy element programu

## 1. Cel ćwiczenia

Celem laboratorium jest **refaktoryzacja**: poprawa wewnętrznej struktury programu z zachowaniem jego dotychczasowej funkcjonalności. Punktem wyjścia będzie program tworzący skorowidz wystąpień słów w pliku tekstowym. Prześledzimy, jak wydzielać funkcje, projektować ich interfejsy, łączyć powiązane dane w struktury i dzielić program na moduły.

**Praca w parach.** Podczas zajęć przygotowujemy plan refaktoryzacji: podział na moduły, interfejsy funkcji i projekt struktur danych (na kartce albo w programie graficznym). **Implementacja refaktoryzacji jest zadaniem do wykonania w domu.**

## 2. Pliki do zajęć

[Pobierz komplet plików (ZIP)](downloads/lab8/lmp8_start.zip). Program wyjściowy: [`index.c`](downloads/lab8/index.c). Kolejne wersje do analizy: [`indx1.c`](downloads/lab8/indx1.c), [`indx2.c`](downloads/lab8/indx2.c), [`indx3.c`](downloads/lab8/indx3.c) oraz [wersja podzielona na moduły (v4)](downloads/lab8/v4.zip). Dodatkowy, krótki plik do testowania: [`przyklad.txt`](downloads/lab8/przyklad.txt).

Wszystkie listingi opisane w oryginalnej instrukcji znajdują się również poniżej. Pliki w katalogu `v4` stanowią **odtworzenie przykładowego podziału na moduły na podstawie pokazanego kodu** — oryginalny PDF zawiera tylko listing końcowej funkcji `main()`, a pozostałe pliki wskazuje w zewnętrznym archiwum.

Przykładowe przygotowanie katalogu:

```bash
mkdir -p ~/lmp/lmp8
cd ~/lmp/lmp8
unzip lmp8_start.zip
```

## 3. Program wyjściowy — `index.c`

Program otrzymuje nazwę pliku jako pierwszy argument, a następnie listę słów do wyszukania. Czyta plik linia po linii i dla każdego słowa wypisuje numery linii, w których znalazł dopasowanie.

W przykładzie z oryginalnych materiałów użyto pliku z tekstem *Przesłania Pana Cogito*:

```text
./a.out ../../lmp6/gr1/dane.3 Cogito czuwaj cogito pocieszy szli Idź idź
słowo "Cogito" wystąpiło w liniach: 3
słowo "czuwaj" wystąpiło w liniach: 38
nie napotkano słowa "cogito"
słowo "pocieszy" wystąpiło w liniach: 36
słowo "szli" wystąpiło w liniach: 5 44
słowo "Idź" wystąpiło w liniach: 5 53
słowo "idź" wystąpiło w liniach: 8 38 49
```

**Pełny kod programu wyjściowego:**

```c
#include <stdio.h> // wiadomo po co
#include <stdlib.h>
#include <string.h> // strstr

#define BUFSIZE 8192   // zakładamy, że linie będą krótsze niż 8kB
#define MAXLINII 1000 // zakładamy, że słowo będzie wystepować w nie więcej, niż 1000 liniach

#define MAXSLOW 100     // skorowidz dla nie więcej, niż 100 słów

char *slowa[MAXSLOW];    // słowa do wyszukiwania
int ile_slow;

int linie[MAXSLOW][MAXLINII]; // tu zapisujemy numery linii
                               // linie[i][0] to licznik
                               // linie[i][1] ... to nr-y linii, w których wystąpiło słowo

int
main( int argc, char **argv ) {
  int i,j;
  int ile_linii;
  char buf[BUFSIZE];

  FILE *in= argc > 1 ? fopen( argv[1], "r" ) : stdin;

  for( i= 2; i < argc; i++ ) {
    slowa[ile_slow]= argv[i];
    linie[ile_slow][0]= 0;
    ile_slow++;
  }

  if( ile_slow == 0 ) {
    fprintf( stderr, "%s: błąd: proszę podać słowa do wyszukiwania\n", argv[0] );
    return EXIT_FAILURE;
  }

  if( in == NULL ) {
    fprintf( stderr, "%s: błąd: nie mogę czytać pliku %s\n", argv[0], argv[1] );
    return EXIT_FAILURE;
  }

  ile_linii= 0;
  while( fgets( buf, BUFSIZE, in ) != NULL ) {
    ile_linii++;
    for( i= 0; i < ile_slow; i++ )
      if( strstr( buf, slowa[i] ) != NULL ) {
        linie[i][0]++;
        linie[i][linie[i][0]]= ile_linii;
      }
  }

  for( i= 0; i < ile_slow; i++ ) {
    if( linie[i][0] > 0 ) {
      printf( "słowo \"%s\" wystąpiło w liniach:", slowa[i] );
      for( j= 1; j <= linie[i][0]; j++ )
        printf( " %d", linie[i][j] );
      printf( "\n" );
    } else {
      printf( "nie napotkano słowa \"%s\"\n", slowa[i] );
    }
  }

  return EXIT_SUCCESS;
}
```

Można go skompilować i uruchomić również na dołączonym krótkim pliku:

```bash
gcc -Wall index.c -o index
./index przyklad.txt Ala kot ma
```

Zauważmy kilka cech tej implementacji:

- Dane programu (`slowa`, `ile_slow`, `linie`) są zmiennymi globalnymi.
- Cała logika — inicjowanie skorowidza, wyszukiwanie i wypisywanie — znajduje się w `main()`.
- `linie[i][0]` przechowuje licznik, a następne pozycje tej samej tablicy przechowują numery linii.
- Ograniczenia `MAXSLOW` i `MAXLINII` narzucają stałe rozmiary danych.
- `strstr()` szuka **fragmentu napisu**, więc `co` znajdzie także w `cokolwiek` lub `nieco`.

Program „jakoś działa”, ale trudno go rozszerzać. Co trzeba byłoby zmienić, aby wyszukiwał tylko całe słowa, sortował wyniki według różnych kryteriów, tworzył raport HTML lub obsługiwał większe pliki? Gdy cały program jest jedną funkcją, trudniej również rozdzielić pracę między kilka osób.

## 4. Pierwszy krok — wydzielenie wypisywania (`indx1.c`)

Wydzielamy wypisywanie wyniku do funkcji `wypisz_skorowidz()`. Zmienne opisujące skorowidz są teraz lokalne w `main()`, a funkcja otrzymuje potrzebne dane przez argumenty.

```c
#include <stdio.h> // wiadomo po co
#include <stdlib.h>
#include <string.h> // strstr

#define BUFSIZE 8192   // zakładamy, że linie będą krótsze niż 8kB
#define MAXLINII 1000 // zakładamy, że słowo będzie wystepować w nie więcej, niż 1000 liniach

#define MAXSLOW 100     // skorowidz dla nie więcej, niż 100 słów

void wypisz_skorowidz( int ile_slow, char *slowa[], int linie[][MAXLINII] );

int
main( int argc, char **argv ) {
  int i;
  int ile_linii;
  char buf[BUFSIZE];

  FILE *in= argc > 1 ? fopen( argv[1], "r" ) : stdin;

  char *slowa[MAXSLOW];   // słowa do wyszukiwania
  int ile_slow;
  int linie[MAXSLOW][MAXLINII]; // tu zapisujemy numery linii
                              // linie[i][0] to licznik
                              // linie[i][1] ... to nr-y linii, w których wystąpiło słowo

  for( i= 2; i < argc; i++ ) {
    slowa[ile_slow]= argv[i];
    linie[ile_slow][0]= 0;
    ile_slow++;
  }

  if( ile_slow == 0 ) {
    fprintf( stderr, "%s: błąd: proszę podać słowa do wyszukiwania\n", argv[0] );
    return EXIT_FAILURE;
  }

  if( in == NULL ) {
    fprintf( stderr, "%s: błąd: nie mogę czytać pliku %s\n", argv[0], argv[1] );
    return EXIT_FAILURE;
  }

  ile_linii= 0;
  while( fgets( buf, BUFSIZE, in ) != NULL ) {
    ile_linii++;
    for( i= 0; i < ile_slow; i++ )
      if( strstr( buf, slowa[i] ) != NULL ) {
        linie[i][0]++;
        linie[i][linie[i][0]]= ile_linii;
      }
  }

  wypisz_skorowidz( ile_slow, slowa, linie );

  return EXIT_SUCCESS;
}

void wypisz_skorowidz( int ile_slow, char *slowa[], int linie[][MAXLINII] ) {
  int i,j;

  for( i= 0; i < ile_slow; i++ ) {
    if( linie[i][0] > 0 ) {
      printf( "słowo \"%s\" wystąpiło w liniach:", slowa[i] );
      for( j= 1; j <= linie[i][0]; j++ )
        printf( " %d", linie[i][j] );
      printf( "\n" );
    } else {
      printf( "nie napotkano słowa \"%s\"\n", slowa[i] );
    }
  }
}
```

Taki podział poprawia czytelność `main()` i pozwala później przenieść `wypisz_skorowidz()` do innego pliku. Zwróć jednak uwagę na **błąd powstały w tej przejściowej wersji**: zmienna lokalna `ile_slow` nie jest zainicjalizowana. W pierwotnym programie była globalna, a więc automatycznie miała początkową wartość zero; po przeniesieniu do funkcji nie ma już takiej gwarancji.

## 5. Drugi krok — wydzielenie inicjalizacji (`indx2.c`)

Wprowadzamy funkcję `zainicjuj_skorowidz()`. Przekazujemy jej adres `ile_slow` (`&ile_slow`), żeby mogła ustawić licznik w funkcji wywołującej. Dzięki temu poprawiamy również błąd z poprzedniej wersji.

```c
#include <stdio.h> // wiadomo po co
#include <stdlib.h>
#include <string.h> // strstr

#define BUFSIZE 8192   // zakładamy, że linie będą krótsze niż 8kB
#define MAXLINII 1000 // zakładamy, że słowo będzie wystepować w nie więcej, niż 1000 liniach

#define MAXSLOW 100     // skorowidz dla nie więcej, niż 100 słów

void zainicjuj_skorowidz( int argc, char **argv, int *ile_slow, char *slowa[], int linie[][MAXLINII] );

void wypisz_skorowidz( int ile_slow, char *slowa[], int linie[][MAXLINII] );

int
main( int argc, char **argv ) {
  int i;
  int ile_linii;
  char buf[BUFSIZE];

  FILE *in= argc > 1 ? fopen( argv[1], "r" ) : stdin;

  char *slowa[MAXSLOW];   // słowa do wyszukiwania
  int ile_slow;
  int linie[MAXSLOW][MAXLINII]; // tu zapisujemy numery linii
                              // linie[i][0] to licznik
                              // linie[i][1] ... to nr-y linii, w których wystąpiło słowo

  zainicjuj_skorowidz( argc, argv, &ile_slow, slowa, linie );

  if( ile_slow == 0 ) {
    fprintf( stderr, "%s: błąd: proszę podać słowa do wyszukiwania\n", argv[0] );
    return EXIT_FAILURE;
  }

  if( in == NULL ) {
    fprintf( stderr, "%s: błąd: nie mogę czytać pliku %s\n", argv[0], argv[1] );
    return EXIT_FAILURE;
  }

  ile_linii= 0;
  while( fgets( buf, BUFSIZE, in ) != NULL ) {
    ile_linii++;
    for( i= 0; i < ile_slow; i++ )
      if( strstr( buf, slowa[i] ) != NULL ) {
        linie[i][0]++;
        linie[i][linie[i][0]]= ile_linii;
      }
  }

  wypisz_skorowidz( ile_slow, slowa, linie );

  return EXIT_SUCCESS;
}

void zainicjuj_skorowidz( int argc, char **argv, int *ile_slow, char *slowa[], int linie[][MAXLINII] ) {
        int i;
        *ile_slow= 0;
  for( i= 2; i < argc; i++ ) {
    slowa[*ile_slow]= argv[i];
    linie[*ile_slow][0]= 0;
    ++ *ile_slow;
  }
}

void wypisz_skorowidz( int ile_slow, char *slowa[], int linie[][MAXLINII] ) {
  int i,j;

  for( i= 0; i < ile_slow; i++ ) {
    if( linie[i][0] > 0 ) {
      printf( "słowo \"%s\" wystąpiło w liniach:", slowa[i] );
      for( j= 1; j <= linie[i][0]; j++ )
        printf( " %d", linie[i][j] );
      printf( "\n" );
    } else {
      printf( "nie napotkano słowa \"%s\"\n", slowa[i] );
    }
  }
}
```

Warto zauważyć, dlaczego modyfikujemy działający program **małymi krokami**. Po każdej zmianie możemy sprawdzić, czy zachowaliśmy jego działanie, zamiast przepisywać wszystko od początku i dopiero na końcu szukać błędów.

Dwa najważniejsze interfejsy na tym etapie to:

```c
void zainicjuj_skorowidz(int argc, char **argv, int *ile_slow,
                         char *slowa[], int linie[][MAXLINII]);
void wypisz_skorowidz(int ile_slow, char *slowa[],
                      int linie[][MAXLINII]);
```

## 6. Trzeci krok — struktura skorowidza i lista (`indx3.c`)

Dotychczasowe funkcje przekazują między sobą kilka powiązanych tablic. Łączymy te dane w jedną strukturę `skorowidz_t`, dzięki czemu argumentem funkcji może być wskaźnik do całego skorowidza.

Jednocześnie zastępujemy tablice numerów linii **listami jednokierunkowymi**. Każdy element listy (`struct e`) przechowuje numer linii i wskaźnik do następnego elementu. Znika ograniczenie wynikające z rozmiaru tablicy `MAXLINII`, ale trzeba zarządzać pamięcią przydzielaną dynamicznie.

```c
#include <stdio.h> // wiadomo po co
#include <stdlib.h>
#include <string.h> // strstr

#define BUFSIZE 8192   // zakładamy, że linie będą krótsze niż 8kB

typedef struct e {
        int nmbr;
        struct e *next;
} * list_t;

list_t dodaj_do_listy( list_t l, int n ) {
  // dopisuje nowy element na koniec listy l
  // nowy element przechowuje n (jego nmbr == n)
        if( l == NULL ) {
                list_t nw= malloc( sizeof *nw );
                nw->nmbr= n;
                nw->next= NULL;
                return nw;
        } else {
                list_t tmp= l;
                while( tmp->next != NULL )
                        tmp= tmp->next;
                tmp->next= malloc( sizeof * (tmp->next) );
                tmp->next->nmbr= n;
                tmp->next->next= NULL;
                return l;
        }
}

typedef struct {
        int ile_slow;
        char **slowa;
        int *licznik;    // w ilu liniach występują słowa
        list_t *linie; // listy zawierające nr linii zawierajacych
} skorowidz_t;

void zainicjuj_skorowidz( int argc, char **argv, skorowidz_t *s );

void dodaj_pozycje_skorowidza( skorowidz_t *skorowidz, int i, int linia );

void wypisz_skorowidz( skorowidz_t *s );

int
main( int argc, char **argv ) {
  int i;
  int ile_linii;
  char buf[BUFSIZE];

  FILE *in= argc > 1 ? fopen( argv[1], "r" ) : stdin;

        skorowidz_t skorowidz;

  zainicjuj_skorowidz( argc, argv, &skorowidz);

  if( skorowidz.ile_slow == 0 ) {
    fprintf( stderr, "%s: błąd: proszę podać słowa do wyszukiwania\n", argv[0] );
    return EXIT_FAILURE;
  }

  if( in == NULL ) {
    fprintf( stderr, "%s: błąd: nie mogę czytać pliku %s\n", argv[0], argv[1] );
    return EXIT_FAILURE;
  }

  ile_linii= 0;
  while( fgets( buf, BUFSIZE, in ) != NULL ) {
    ile_linii++;
    for( i= 0; i < skorowidz.ile_slow; i++ )
      if( strstr( buf, skorowidz.slowa[i] ) != NULL ) {
                                 dodaj_pozycje_skorowidza( &skorowidz, i, ile_linii );
      }
  }

  wypisz_skorowidz( &skorowidz );

  return EXIT_SUCCESS;
}

void zainicjuj_skorowidz( int argc, char **argv, skorowidz_t * skorowidz ) {
        int i;
        skorowidz->ile_slow= argc-2;
        skorowidz->slowa = malloc( skorowidz->ile_slow * sizeof * skorowidz->slowa );
        skorowidz->licznik = malloc( skorowidz->ile_slow * sizeof * skorowidz->licznik );
        skorowidz->linie = malloc( skorowidz->ile_slow * sizeof * skorowidz->linie );
  for( i= 2; i < argc; i++ ) {
    skorowidz->slowa[i-2]= argv[i];
    skorowidz->licznik[i-2]= 0;
                skorowidz->linie[i-2]= NULL;
  }
}

void dodaj_pozycje_skorowidza( skorowidz_t *skorowidz, int i, int linia ) {
        skorowidz->licznik[i]++;
        skorowidz->linie[i]= dodaj_do_listy( skorowidz->linie[i], linia );
}

void wypisz_skorowidz( skorowidz_t *skorowidz ) {
  int i,j;

  for( i= 0; i < skorowidz->ile_slow; i++ ) {
    if( skorowidz->licznik[i] > 0 ) {
                        list_t tmp= skorowidz->linie[i];
      printf( "słowo \"%s\" wystąpiło w liniach:", skorowidz->slowa[i] );
      while( tmp != NULL ) {
        printf( " %d", tmp->nmbr );
                                 tmp= tmp->next;
                        }
      printf( "\n" );
    } else {
      printf( "nie napotkano słowa \"%s\"\n", skorowidz->slowa[i] );
    }
  }
}
```

Najważniejsze elementy nowej organizacji:

- `list_t` — lista numerów linii; funkcja `dodaj_do_listy()` dopisuje kolejny numer.
- `skorowidz_t` — wspólna struktura przechowująca słowa, liczniki i listy wystąpień.
- `zainicjuj_skorowidz()` — tworzy początkowy stan skorowidza.
- `dodaj_pozycje_skorowidza()` — rejestruje wystąpienie słowa w danej linii.
- `wypisz_skorowidz()` — prezentuje zgromadzone wyniki.

To przykład pokazujący zmianę sposobu organizacji danych, a nie gotowa uniwersalna biblioteka: oryginalny kod m.in. nie zawiera pełnej obsługi niepowodzeń `malloc()` ani zwalniania przydzielonej pamięci.

## 7. Czwarty krok — podział na moduły (`v4`)

Z poprzedniej wersji można wydzielić trzy części programu:

| Moduł | Zawartość |
|---|---|
| `list.h`, `list.c` | Struktura i operacje na liście jednokierunkowej |
| `skorowidz.h`, `skorowidz.c` | Struktura danych skorowidza oraz jego operacje |
| `indx4.c` | `main()` — sterowanie: otwarcie pliku, odczyt linii, wywoływanie pozostałych funkcji |

Pliki nagłówkowe (`.h`) określają **interfejsy** dostępne dla innych modułów, a pliki `.c` przechowują implementację. Dzięki temu zmiany np. w sposobie przechowywania numerów linii nie muszą wymagać przepisywania funkcji `main()`.

W oryginalnej instrukcji pokazano tylko końcowy plik `indx4.c`:

```c
#include <stdio.h> // wiadomo po co
#include <stdlib.h>
#include <string.h> // strstr

#include "list.h"
#include "skorowidz.h"

#define BUFSIZE 8192   // zakładamy, że linie będą krótsze niż 8kB

int
main( int argc, char **argv ) {
  int i;
  int nr_linii;
  char buf[BUFSIZE];

  FILE *in= argc > 1 ? fopen( argv[1], "r" ) : stdin;

  skorowidz_t skorowidz;

  zainicjuj_skorowidz( argc, argv, &skorowidz);

  if( skorowidz.ile_slow == 0 ) {
    fprintf( stderr, "%s: błąd: proszę podać słowa do wyszukiwania\n", argv[0] );
    return EXIT_FAILURE;
  }

  if( in == NULL ) {
    fprintf( stderr, "%s: błąd: nie mogę czytać pliku %s\n", argv[0], argv[1] );
    return EXIT_FAILURE;
  }

  nr_linii= 0;
  while( fgets( buf, BUFSIZE, in ) != NULL ) {
    nr_linii++;
    for( i= 0; i < skorowidz.ile_slow; i++ )
      if( strstr( buf, skorowidz.slowa[i] ) != NULL ) {
        dodaj_pozycje_skorowidza( &skorowidz, i, nr_linii );
      }
  }

  wypisz_skorowidz( &skorowidz );

  return EXIT_SUCCESS;
}
```

W `main()` pozostało sterowanie programem. Szczegóły list i skorowidza znajdują się w osobnych plikach. **Przykładowy podział na pliki** można obejrzeć w [paczce `v4.zip`](downloads/lab8/v4.zip). Po jej rozpakowaniu da się skompilować program poleceniem:

```bash
gcc -Wall v4/indx4.c v4/skorowidz.c v4/list.c -o skorowidz
```

## 8. Zadanie na zaliczenie

Zmodyfikuj program `index.c`, przygotowując własną refaktoryzację. Wymagania z oryginalnej instrukcji:

1. Zaprojektuj strukturę kodu i **interfejsy między modułami i funkcjami**.
2. Podziel program na funkcje odpowiedzialne za **sterowanie** (`main()`), **wyszukiwanie słów w linii** oraz **wypisywanie skorowidza**.
3. Rozdziel funkcje pomiędzy pliki `.c` i `.h` w sposób pozwalający niezależnie pracować nad różnymi częściami programu.
4. Przygotuj **Makefile**, który automatyzuje kompilację.
5. Zaproponuj **inny sposób reprezentacji danych niż pokazane listy**: do przechowywania numerów linii użyj **wektorów o zmiennej długości**.
6. Popraw wyszukiwanie, aby znajdowało **całe słowa**, ale nie ich fragmenty (np. `co` nie powinno być odnalezione w `cokolwiek`).

Rozwiązanie powinno zachowywać co najmniej funkcjonalność programu wyjściowego. Podczas zajęć **przygotowujemy w parach plan** podziału na moduły, struktur danych i interfejsów funkcji. **Kod implementujemy w domu.**

**Źródło materiałów:** archiwalne *LMP/7 — Funkcja jako podstawowy element programu* (WikiDyd PW). Zachowano wszystkie pięć pełnych listingów z instrukcji; pomocnicze pliki modułowe `v4` odtworzono na podstawie pokazanego `indx3.c` i `indx4.c`.

