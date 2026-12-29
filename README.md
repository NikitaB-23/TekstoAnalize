# Teksto analizė naudojant asociatyvius konteinerius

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
