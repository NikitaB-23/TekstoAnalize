# Teksto analizė naudojant asociatyvius konteinerius (v1.0)

## Aprašymas

Programa skirta teksto analizei: nuskaito tekstą iš failo, suskaičiuoja kiekvieno skirtingo žodžio pasikartojimus, sukuria cross-reference lentelę (nurodo, kuriose teksto eilutėse žodis buvo paminėtas) ir išrenka visus URL adresus (tiek pilnus, tiek sutrumpintus).

Užduotis realizuota naudojant **asociatyvius konteinerius**:
- `std::map<std::string, int>` – žodžių pasikartojimų skaičiavimui;
- `std::map<std::string, std::vector<int>>` – cross-reference lentelės kūrimui;
- `std::set<std::string>` – unikalių URL adresų saugojimui.

Palyginus su sekos konteineriais (`std::vector`, `std::list`), asociatyvūs konteineriai užtikrina greitesnę paiešką ir automatinį elementų surūšiavimą pagal raktą.

## Projekto struktūra

```text
TekstoAnalize/
├── TekstoAnalize.h        – funkcijų deklaracijos
├── TekstoAnalize.cpp      – funkcijų realizacija
├── main.cpp               – programos paleidimas
├── testai.cpp             – unit testai
├── tekstas.txt            – analizuojamas tekstas (≥1000 žodžių)
├── CMakeLists.txt         – CMake konfigūracija
├── Doxyfile               – Doxygen konfigūracija
├── .gitignore             – ignoruojami failai
├── docs/html/             – Doxygen HTML dokumentacija
├── images/                – ekrano nuotraukos
└── README.md              – ši instrukcija
```

## Kaip veikia programa

1. **`nuskaitytiTeksta()`** – nuskaito `tekstas.txt` eilutėmis į `std::vector<std::string>`.
2. **`isvalytiEilute()`** – pašalina skyrybos ženklus ir paverčia raides mažosiomis.
3. **`skaiciuotiZodzius()`** – suskaičiuoja kiekvieno žodžio pasikartojimus į `std::map<std::string, int>`.
4. **`isvestiZodzius()`** – į `zodziai.txt` išveda žodžius, pasikartojusius daugiau nei 1 kartą.
5. **`kurtiCrossReference()`** – sukuria `std::map<std::string, std::vector<int>>`, kur kiekvienam žodžiui nurodo eilučių numerius.
6. **`isvestiCrossReference()`** – į `cross_reference.txt` išveda cross-reference lentelę.
7. **`rastiURL()`** – naudojant `std::regex` išrenka URL adresus (pilnus `https://...`, `http://...`, `www....` ir sutrumpintus `vu.lt`, `saitas.xyz` ir t.t.).
8. **`isvestiURL()`** – į `urls.txt` ir ekraną išveda unikalius URL adresus.

## Duomenų įvestis ir išvestis

| Operacija | Failas / kanalas | Paaiškinimas |
|---|---|---|
| Įvestis | `tekstas.txt` | Tekstas, kurį analizuojame (≥1000 žodžių) |
| Išvestis | `zodziai.txt` | Žodžiai, pasikartoję >1 kartą, ir jų kiekiai |
| Išvestis | `cross_reference.txt` | Žodis → eilutės numeriai |
| Išvestis | `urls.txt` | Rasti unikalūs URL adresai |
| Išvestis | Ekranas (`std::cout`) | Rasti URL adresai ir pranešimas apie baigtą analizę |

## Kompiliavimas ir paleidimas

### Per CMake (terminalas)
```cmd
cmake -B build -G "MinGW Makefiles"
cmake --build build
build\programa.exe
```

### Per g++ (terminalas)
```cmd
set PATH=%PATH%;C:\Program Files\CodeBlocks\MinGW\bin
g++ -std=c++17 main.cpp TekstoAnalize.cpp -I. -o programa.exe
programa.exe
```

### Programos paleidimas per cmd
```cmd
cd C:\Users\USER\Desktop\Objektinis\TekstoAnalize
set PATH=%PATH%;C:\Program Files\CodeBlocks\MinGW\bin
g++ -std=c++17 main.cpp TekstoAnalize.cpp -I. -o programa.exe
programa.exe
```

Po paleidimo terminale pamatysite rastus URL adresus ir pranešimą, kad rezultatai įrašyti į failus.

## Unit testai

Programoje realizuoti automatiniai unit testai (`testai.cpp`), tikrinantys:
- žodžių skaičiavimą (`std::map`),
- skyrybos ženklų šalinimą,
- didžiųjų/mažųjų raidžių konvertavimą,
- cross-reference lentelės kūrimą,
- URL adresų radimą (pilnus ir sutrumpintus).

### Testų paleidimas per cmd
```cmd
cd C:\Users\USER\Desktop\Objektinis\TekstoAnalize
set PATH=%PATH%;C:\Program Files\CodeBlocks\MinGW\bin
g++ -std=c++17 testai.cpp TekstoAnalize.cpp -I. -o testai.exe
testai.exe
```

### Testų rezultatai

![Unit testų rezultatai](images/unit_tests.png)

Paleidus testus gaunama: `15 PASS, 0 FAIL`.

### Sąmoningai sugadinto testo demonstracija

Siekiant įrodyti, kad testai tikrai tikrina logiką (o ne visada grąžina `PASS`), buvo specialiai pakeista viena reikšmė teste:
```cpp
check(kiekiai["vilnius"] == 999, "Zodzio 'vilnius' kiekis");
```
Paleidus testus gaunama: `14 PASS, 1 FAIL`.

![Sugadinto testo rezultatas](images/unit_tests_fail.png)

Tai įrodo, kad testų sistema realiai reaguoja į klaidas ir gali aptikti neteisingą logiką.

## Doxygen dokumentacija

Dokumentacija sugeneruota naudojant Doxygen įrankį iš `TekstoAnalize.h` failo komentarų (`/** ... */`).

### Dokumentacijos atidarymas naršyklėje

**Per Windows Explorer:**
```text
docs\html\index.html
```

**Per cmd terminalą:**
```cmd
start docs\html\index.html
```

**Per naršyklės adreso juostą:**
```text
file:///C:/Users/USER/Desktop/Objektinis/TekstoAnalize/docs/html/index.html
```

### Dokumentacijos sugeneravimas iš naujo
```cmd
cd C:\Users\USER\Desktop\Objektinis\TekstoAnalize
"C:\Program Files\doxygen\bin\doxygen.exe" Doxyfile
```

![Doxygen dokumentacija](images/doxygen.png)

## Naudojami konteineriai ir jų pagrindimas

| Konteineris | Paskirtis | Kodėl pasirinktas |
|---|---|---|
| `std::vector<std::string>` | Teksto eilučių saugojimas | Sekos konteineris, tinka eilučių tvarkai išlaikyti |
| `std::map<std::string, int>` | Žodžių kiekiai | Asociatyvus, O(log n) paieška, automatiškai rūšiuoja pagal žodį |
| `std::map<std::string, std::vector<int>>` | Cross-reference | Raktas – žodis, reikšmė – eilučių sąrašas |
| `std::set<std::string>` | Unikalūs URL | Asociatyvus, automatiškai pašalina dublikatus |

## Parametrai ir testavimo sąlygos

- **Kompiliatorius:** GNU GCC (MinGW per Code::Blocks)
- **C++ standartas:** C++17
- **Operacinė sistema:** Windows 11
- **Teksto failas:** Vikipedijos straipsnis apie Vilniaus universitetą (≥1000 žodžių) + papildomi URL adresai
- **Testuojama:** 15 unit testų

## Versijų istorija

- **v1.0:** Sukurta teksto analizės programa su asociatyviais konteineriais (`map`, `set`), cross-reference lentele, URL paieška (`std::regex`), unit testais (`15 PASS`), Doxygen dokumentacija, CMake ir README.

---

*Projekto autorius: Nikita Bolzan*
