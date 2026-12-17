# WordLab — czy model językowy znajdzie najlepszy ruch?

**Języki i metodyka programowania • projekt końcowy w C • 3 tygodnie • zespoły dwuosobowe • 40 pkt**

Na planszy leżą już słowa KOT i TOM. Macie litery D, A i M. Ile punktów zdobędziecie, układając DOM? Łatwo przeoczyć, że w poprzek powstaje jeszcze jedno słowo. Napiszecie program, który sprawdzi ruch, znajdzie najlepsze rozwiązanie i oceni odpowiedzi modelu językowego.

[Pobierzcie pliki wejściowe, punktację liter, generator poleceń i tester (ZIP)](WordLab-JIMP-student.zip)

## 1. Co trzeba zrobić?

Napiszcie w C program konsolowy `wordlab` z trzema obowiązkowymi trybami.

| Tryb | Zadanie |
| --- | --- |
| `check` | Sprawdźcie, czy wskazany ruch jest legalny. Jeśli tak, obliczcie jego wartość. |
| `solve` | Znajdźcie ruch o największej liczbie punktów. Wystarczy sprawdzić wszystkie słowa, pozycje i oba kierunki. |
| `evaluate` | Oceńcie listę odpowiedzi dotyczących jednej planszy. Porównajcie punkty zadeklarowane z rzeczywistymi. |

Każde uruchomienie dotyczy jednej pozycji. W trybie `evaluate` każdą odpowiedź sprawdzacie na tej samej, niezmienionej planszy. Program nie zmienia plików wejściowych. Nie ma losowania liter, blanków, pól premiowych ani premii za zużycie wszystkich płytek.

Wykonajcie też trzy próby z darmowym modelem językowym i przygotujcie krótkie sprawozdanie. Podstawa to **30 pkt** (25 za pracę pary i 5 za indywidualną obronę). Za rozszerzenia para może uzyskać dodatkowo **do 10 pkt**. Szczegóły znajdziecie w sekcji 8.

## 2. Przykład jednego ruchu

W pliku `przyklady/A.txt` znajduje się plansza o 7 wierszach i 7 kolumnach. Kropka oznacza puste pole. Litery dostępne do dołożenia to `DAM`. Słownik w tym przykładzie zawiera wyłącznie `DAM DO DOM KOT OD TOM`.

```text
Przed ruchem     Po ruchu 4 4 H DOM
.......          .......
.......          .......
..KOT..          ..KOT..
....O..          ...DOM.
....M..          ....M..
.......          .......
.......          .......
```

Ruch `4 4 H DOM` zaczyna się w czwartym wierszu i czwartej kolumnie. Dokładacie D i M. Litera O jest już na planszy.

| Słowo | Skąd się wzięło? | Punkty |
| --- | --- | ---: |
| DOM | Nowe słowo poziome | 2 + 1 + 3 = 6 |
| OD | Nowe słowo pionowe w kolumnie 4 | 1 + 2 = 3 |
| KOT, TOM | Istniały przed ruchem i nie zmieniły się | 0 |
| **Razem** | | **9** |

W tym zadaniu 9 to najlepszy wynik. Przy tym samym układzie liter i innym słowniku optimum może być inne.

## 3. Zasady gry i punktacja

### Jak zapisać ruch?

Podajcie `WIERSZ KOLUMNA KIERUNEK SLOWO`. Numerujemy od 1, od lewego górnego rogu. Kierunek `H` oznacza w prawo, `V` w dół. Podajemy początek i **całe słowo po ruchu**, wraz z literami zastanymi. Gdy do `KOT` dokładacie Y, zgłaszacie `KOTY` od pola K.

### Kiedy ruch jest poprawny?

1. Słowo ma co najmniej dwie litery i mieści się na planszy. Może kończyć się na samym brzegu.
2. Istniejące litery muszą pasować. Nie można ich przesunąć ani zmienić. Bezpośrednio przed słowem i za nim w jego osi musi być puste pole lub krawędź planszy.
3. Wypełniacie wszystkie puste miejsca słowa i dokładacie co najmniej jedną płytkę. Każdą dostępną płytkę można wykorzystać raz. Dwie nowe litery A wymagają dwóch płytek A. Litery zastane nie zużywają płytek.
4. Na niepustej planszy wykorzystajcie co najmniej jedną zastaną literę albo umieśćcie nową płytkę obok starej tak, aby stykały się bokiem. Sam styk narożnikami nie wystarczy.
5. Na pustej planszy słowo musi przejść przez pole `((R+1)/2, (C+1)/2)`. R i C to liczby wierszy i kolumn. Stosujemy dzielenie całkowite. Dla planszy 4 × 6 jest to pole (2, 3).
6. Słowo główne musi występować w słowniku. Przy każdej **nowej** płytce odczytajcie cały nieprzerwany ciąg liter w poprzek, włącznie z literami po obu stronach płytki. Czytajcie w prawo lub w dół. Każdy taki ciąg długości co najmniej 2 również musi być słowem ze słownika. Samotna litera nie tworzy słowa poprzecznego.

### Jak liczyć punkty?

Wartości liter podaje dostarczony plik `points.h`. Dla litery `ch` z zakresu A–Z użyjcie `LETTER_POINTS[ch - 'A']`. Zsumujcie wartości wszystkich liter słowa głównego i każdego powstałego słowa poprzecznego. Wliczajcie litery zastane. Wspólna płytka punktuje w każdym utworzonym słowie. Dwa identyczne słowa w różnych miejscach liczymy osobno.

Jeśli jedna płytka tworzy dwa słowa, można podać dowolne z nich jako główne. Na planszy A ruchy `4 4 H DO` i `3 4 V OD` opisują dołożenie tej samej litery D. Oba dają 6 punktów.

### Co z remisem lub brakiem ruchu?

Przy remisie akceptujemy dowolny legalny ruch o maksymalnej punktacji. Decyzja `PASS` jest poprawna tylko wtedy, gdy nie istnieje legalny ruch. Dotyczy to m.in. pustego zestawu liter i całkowicie zapełnionej planszy.

## 4. Pliki wejściowe

Wszystkie pliki gry są tekstowe. Możecie założyć, że ich struktura jest poprawna, a rekordy są oddzielone znakami końca wiersza. Ostatni wiersz może nie mieć końcowego znaku nowej linii. Litery na planszy, w zestawie i w słowach to wielkie litery ASCII A–Z. Liczby zapisujemy dziesiętnie, bez znaku i bez zer wiodących poza samym `0`. Propozycje ruchów mogą łamać zasady gry.

### Słownik — `przyklady/dictionary.txt`

Jedno słowo w wierszu, bez nagłówka. Od 1 do 100 000 różnych słów długości 2–31. Kolejność dowolna. O dopuszczalności słowa decyduje wyłącznie przekazany słownik.

```text
DAM
DO
DOM
KOT
OD
TOM
```

### Plansza i zestaw liter — `przyklady/A.txt`

Pierwszy wiersz zawiera R i C, każda liczba od 1 do 31. Następuje R wierszy po C znaków bez spacji. Ostatni wiersz zawiera od 1 do 15 dostępnych liter lub pojedynczy znak `-` dla pustego zestawu. Pozycja startowa jest poprawna. Nie sprawdzacie, jak powstała. Może zawierać tylko jedną literę.

```text
7 7
.......
.......
..KOT..
....O..
....M..
.......
.......
DAM
```

### Odpowiedzi dla jednej planszy — `przyklady/answers.txt`

Każdy wiersz zawiera identyfikator próby i jedną odpowiedź. Identyfikator ma 1–32 znaki spośród liter ASCII, cyfr, `_` i `-`. Pola rozdziela pojedyncza spacja. Po identyfikatorze występuje ruch i deklarowana liczba punktów, samo `PASS` albo znacznik `FORMAT_ERROR`. W zapisie ruchu słowo ma 2–31 liter, a kierunek to `H` lub `V`. Współrzędne i zadeklarowane punkty są liczbami całkowitymi od 0 do 999999. Te same zasady zapisu ruchu obowiązują w `check`, gdzie nie podajecie punktacji. Współrzędna 0 jest poza planszą.

```text
m1 4 4 H DOM 9
m2 5 3 H DAM 6
m3 4 4 H DOM 6
m4 1 1 H DAM 6
m5 PASS
m6 FORMAT_ERROR
```

## 5. Uruchamianie i dokładny format wyników

Rozpakujcie ZIP w katalogu projektu. Sami przygotujcie Makefile i program. Po kompilacji pliki `wordlab`, `points.h` i `test.py` powinny leżeć obok katalogów `przyklady`, `eksperyment` i `wydajnosc`. Poniższe polecenia uruchomcie po kompilacji przez `make`. Na standardowe wyjście wypisujcie wyłącznie wynik, z jedną spacją między polami i końcem wiersza po każdym rekordzie.

Pliki `*.solve.txt` pokazują po jednym poprawnym maksimum. Tester dopuszcza wszystkie remisy z `optima.tsv`. Pliki `*.expected.txt` zawierają wiersze odpowiedzi bez pierwszej linii `BEST`, którą tester sprawdza osobno.

### `check` — pojedynczy ruch

```sh
./wordlab check przyklady/dictionary.txt przyklady/A.txt 4 4 H DOM
```

Przekażcie cztery pola ruchu jako osobne argumenty, bez wspólnego cudzysłowu. Wynik to `VALID 9`. Dla ruchu nielegalnego wypiszcie `INVALID`. Można też podać samo `PASS` zamiast czterech pól ruchu. Wynik to `VALID PASS`, gdy nie ma ruchu, lub `INVALID`, gdy ruch istnieje.

| Inne argumenty ruchu dla A | Wynik | Dlaczego? |
| --- | --- | --- |
| `3 3 H KOT` | `INVALID` | Nie dołożono żadnej płytki. |
| `3 5 V TO` | `INVALID` | To fragment słowa TOM. |
| `2 4 V DOM` | `INVALID` | Powstałoby niedopuszczalne słowo MO. |
| `5 3 H DAM` | `VALID 6` | M leży już na planszy. |

### `solve` — dokładne maksimum

```sh
./wordlab solve przyklady/dictionary.txt przyklady/A.txt
```

Wypiszcie jeden wiersz z ruchem i wynikiem, tutaj `4 4 H DOM 9`. Gdy ruch nie istnieje, wypiszcie `PASS`.

### `evaluate` — porównanie odpowiedzi

```sh
./wordlab evaluate przyklady/dictionary.txt przyklady/A.txt przyklady/answers.txt
```

Najpierw wypiszcie `BEST` i wynik trybu `solve` dla tej planszy. Następnie dla każdej próby w kolejności z pliku wypiszcie identyfikator, legalność decyzji, punkty deklarowane i punkty rzeczywiste. Znak `-` oznacza brak wartości.

```text
BEST 4 4 H DOM 9
m1 VALID 9 9
m2 VALID 6 6
m3 VALID 6 9
m4 INVALID 6 -
m5 INVALID - -
m6 INVALID - -
```

Próba m3 jest legalna i optymalna, chociaż model błędnie policzył punkty. Dla nielegalnego ruchu zachowajcie deklarację, a w miejscu rzeczywistej wartości wypiszcie `-`. Dla `PASS` obie wartości to `-`, niezależnie od legalności decyzji. Dla `FORMAT_ERROR` zawsze wypiszcie `INVALID - -` po identyfikatorze. Dla planszy bez ruchu pierwszy wiersz to `BEST PASS`, a poprawne pasowanie ma wynik `VALID - -`. Zwykły ruch na takiej planszy jest nielegalny.

## 6. Implementacja i testy

- Napiszcie program wieloplikowy w C17. W środowisku laboratoryjnym możecie też używać funkcji POSIX, np. `getline`. Użyjcie struktur, dynamicznej tablicy dwuwymiarowej lub ciągłego bloku indeksowanego wierszami i kolumnami oraz dynamicznie przechowywanego słownika. Dobierzcie pamięć do rzeczywistych danych.
- Zaprojektujcie wspólną funkcję oceny ruchu dla trzech trybów. Sprawdzenie kandydata nie może zmieniać pozycji przy kolejnej próbie.
- Obsłużcie błędy otwarcia plików i alokacji pamięci. Przy błędzie wykonania wypiszcie komunikat na `stderr` i zakończcie program kodem niezerowym. Prawidłowo oceniony nielegalny ruch to normalny wynik z kodem 0. Zwalniajcie przydzieloną pamięć.
- Przygotujcie cele `make` i `make clean`. Kompilujcie z `-std=c17 -Wall -Wextra -Wpedantic`. Korzystajcie z Gita. Obie osoby powinny umieć wyjaśnić działanie programu.
- Uruchomcie `python3 test.py ./wordlab` i dodajcie własne przypadki brzegowe. Tester i generator wymagają Pythona 3.9 lub nowszego, bez dodatkowych pakietów. Wszystkie trzy tryby implementujecie samodzielnie w C. Tester sprawdza wyniki podstawy. Limit 30 sekund na wywołanie chroni przed zawieszeniem. Rozszerzenia, kod, pamięć i sprawozdanie ocenią prowadzące osobno.

## 7. Eksperyment i krótkie sprawozdanie

Wykonajcie **trzy próby na parę**. Skorzystajcie z plansz P1, P3 i P5 oraz wspólnego słownika z katalogu `eksperyment`. Najpierw wyznaczcie optimum własnym programem. Następnie dla każdej planszy przygotujcie polecenie, np. dla P1:

```sh
python3 generate_prompt.py eksperyment/dictionary.txt eksperyment/P1.txt > prompt.txt
```

Zapisujcie każdą próbę w osobnym katalogu lub używajcie różnych nazw plików. Wklejcie polecenie w nowej rozmowie w bezpłatnej usłudze WWW, np. ChatGPT lub Gemini. Nie potrzeba płatnej subskrypcji ani API. Dla każdej planszy zachowajcie pierwszą odpowiedź bez korekty. Utwórzcie osobny plik odpowiedzi dla tej planszy, dodając identyfikator przed odpowiedzią. Jeśli model dodał komentarz, pominął punktację ruchu lub w inny sposób naruszył format z sekcji 4, wpiszcie po identyfikatorze `FORMAT_ERROR`. Ruch zgodny z formatem, ale nielegalny, przepiszcie bez zmian. Program w C otrzymuje już przygotowany plik. Zachowajcie też oryginalną odpowiedź.

Przykładowo odpowiedź `3 2 H KOTY 6` zapiszcie jako `proba1 3 2 H KOTY 6` w pliku `moje-P1.txt`. Dla każdej planszy użyjcie słownika z tego samego katalogu.

```sh
./wordlab evaluate eksperyment/dictionary.txt eksperyment/P1.txt moje-P1.txt
```

Przy remisie porównujcie punktację legalnych ruchów. Na planszy P1 zarówno `2 3 V DOM`, jak i `3 2 H KOTY` dają maksymalny wynik 6. Do modelu wklejajcie wyłącznie tekst z generatora.

W razie braku dostępu użyjcie odpowiednich plików `P1.answers.txt`, `P3.answers.txt` i `P5.answers.txt` z tego samego katalogu. Zaznaczcie w sprawozdaniu, które odpowiedzi są syntetyczne. Oceniana jest poprawność analizy, niezależnie od wyników modelu.

### Jedno sprawozdanie na parę, około jednej strony

Przekażcie prowadzącym plik `sprawozdanie.md` lub PDF. Wystarczą cztery krótkie części.

1. **Autorzy i podział pracy.** Kto odpowiadał za które moduły? Jak integrowaliście kod?
2. **Implementacja.** Jak przechowujecie planszę i słownik? Jak szukacie optimum i kiedy zwalniacie pamięć?
3. **Wyniki.** Podajcie datę, nazwę usługi i model, jeśli jest widoczny, albo źródło danych zastępczych. Uzupełnijcie tabelę.
4. **Wnioski.** Wyjaśnijcie ręcznie jeden wynik, opiszcie jeden własny test brzegowy i podajcie, co wykazał. Wymieńcie zrealizowane rozszerzenia i sposób ich sprawdzenia.

| Plansza | Odpowiedź | Legalna? | Deklaracja | Wynik rzeczywisty | Optimum lub PASS |
| --- | --- | --- | ---: | ---: | --- |
| P1 | | | | | |
| P3 | | | | | |
| P5 | | | | | |

Dołączcie kod źródłowy, pliki nagłówkowe, Makefile, własne testy, pliki z eksperymentu oraz historię pracy w Git. Jeśli wybraliście pomiary, dołączcie do sprawozdania tabelę wyników jako załącznik.

## 8. Punktacja projektu — 40 ze 130 pkt za przedmiot

**Każda osoba może uzyskać do 40 pkt.** Do wspólnego wyniku pary za podstawową implementację, sprawozdanie i rozszerzenia doliczamy punkty za indywidualną obronę. Poniżej opisujemy również zasadę unieważnienia punktacji.

### Podstawa — 30 pkt

#### Praca w parze — 25 pkt

| Element | Maks. pkt |
| --- | ---: |
| Wczytywanie danych, struktury i dynamiczna reprezentacja planszy oraz słownika | 3 |
| Legalność ruchu, dostępność liter, granice i połączenie z planszą | 4 |
| Wykrywanie słów poprzecznych i obliczanie punktacji | 3 |
| Dokładne wyszukiwanie najlepszego ruchu, remisy i brak ruchu | 4 |
| Tryb `evaluate` i trzy próby eksperymentu | 3 |
| Modularność, czytelność, obsługa błędów i zwalnianie pamięci | 3 |
| Własne testy, Makefile, współpraca w Git | 2 |
| Sprawozdanie — po 1 pkt za opis rozwiązania i podziału pracy, tabelę oraz analizę przykładu | 3 |
| **Razem** | **25** |

#### Obrona indywidualna — 5 pkt na osobę

Każda osoba odpowiada samodzielnie, korzystając z kodu pary. Pytania mogą dotyczyć dowolnej części programu, również tej napisanej przez drugą osobę. Prowadzące oceniają całą obronę w skali od 0 do 5 pkt.

> **Ważne!** Jeśli podczas obrony prowadzące stwierdzą, że dana osoba nie rozumie przedstawionego rozwiązania, unieważnią jej punktację za cały projekt. Oznacza to **0/40 pkt** dla tej osoby, włącznie z punktami za pracę wspólną i rozszerzenia. Wynik drugiej osoby z pary jest oceniany niezależnie.

**Przykładowe pytania** (prowadzące mogą zadać również inne pytania)

- Dlaczego na planszy A ruch `4 4 H DOM` daje 9 punktów? Który fragment kodu uwzględnia słowo poprzeczne?
- Co się zmieni, jeśli z zestawu liter usuniemy M?
- Jak program przechowuje słownik? Gdzie przydziela i zwalnia pamięć?
- Jak program ustala, że na danej planszy jedyną poprawną odpowiedzią jest `PASS`?
- Jak tryb `evaluate` rozpoznaje poprawny ruch z błędnie podaną punktacją?

### Rozszerzenia do wyboru — do 10 pkt łącznie na parę

Wybierzcie dowolną kombinację. Dodatkowe funkcje uruchamiajcie osobno, zachowując format trzech podstawowych trybów. Opiszcie w sprawozdaniu, jak je uruchomić. Za tę samą zmianę punkty przyznajemy raz.

| Rozszerzenie | Co należy pokazać | Maks. pkt |
| --- | --- | ---: |
| Diagnostyka | Rozróżnijcie co najmniej pięć przyczyn odrzucenia ruchu, opiszcie ich kolejność i przygotujcie testy. | 3 |
| Własna punktacja | Wczytajcie wartości liter z pliku i pokażcie pozycję, w której zmienia się najlepszy ruch. | 2 |
| Raport zbiorczy | Przetwórzcie wiele plansz i przygotujcie CSV dla co najmniej dwóch zestawów odpowiedzi. Osobno policzcie legalność, optymalność, trafność punktacji i poprawne pasowania. | 5 |
| Ranking ruchów | Wypiszcie do k najlepszych różnych ruchów. Porównujcie zbiory dołożonych płytek, uwzględnijcie remisy i przypadek mniej niż k ruchów. | 5 |
| Optymalizacja | Zaimplementujcie drugą strategię wyszukiwania. Sprawdźcie zgodność wyników, porównajcie czas i pamięć dla trzech rozmiarów słownika. Wyjaśnijcie wyniki. | 5 |
| Eksperyment porównawczy | Przygotujcie w C dwa równoważne warianty każdej z co najmniej trzech pozycji, np. transpozycje. Sprawdźcie, czy maksymalna punktacja jest taka sama, i porównajcie odpowiedzi tego samego modelu w parach. | 5 |
| Rozgrywka z historią | Obsłużcie naprzemienne ruchy dwóch graczy z podanymi zestawami, aktualizację planszy, płytek i wyników, cofanie oraz zapis i odtworzenie partii. Bez dobierania liter. | 10 |

Przykładowo ranking i optymalizacja pozwalają zdobyć komplet punktów za rozszerzenia. Tyle samo można uzyskać za raport zbiorczy i eksperyment porównawczy.

Do pomiarów wykorzystajcie planszę `wydajnosc/bench.txt` oraz słowniki `dict_1000.txt`, `dict_10000.txt` i `dict_100000.txt` z tego samego katalogu. Zawierają głównie sztuczne ciągi znaków. Nie są wymagane w podstawowej części projektu.

## 9. Jak rozłożyć pracę na trzy tygodnie?

| Tydzień | Cel na laboratorium (90 minut) | Co dokończyć w parze |
| --- | --- | --- |
| 1 | Przeliczcie przykład A. Uzgodnijcie struktury, interfejsy, własność pamięci i podział pracy. | Odczyt danych, Makefile i pierwsze testy `check`. |
| 2 | Połączcie moduły. Sprawdźcie słowa poprzeczne i przypadki brzegowe. | Uruchomcie `solve` i `evaluate`. Wybierzcie rozszerzenia. |
| 3 | Sprawdźcie wyniki i pamięć. Omówcie najtrudniejszy przypadek z prowadzącymi. | Zakończcie eksperyment, rozszerzenia i sprawozdanie. Każda osoba przygotowuje się do samodzielnej obrony. |
