#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <sstream>
#include "TekstoAnalize.h"

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "[PASS] " << name << "\n";
        ++passed;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++failed;
    }
}

int main() {
    std::cout << "=== TEKSTO ANALIZES UNIT TESTAI ===\n";

    {
        std::vector<std::string> eilutes = {
            "Vilnius yra miestas. Vilnius yra gražus.",
            "Vilnius turi istoriją."
        };
        auto kiekiai = skaiciuotiZodzius(eilutes);
        check(kiekiai["vilnius"] == 999, "Zodzio 'vilnius' kiekis");
        check(kiekiai["yra"] == 2, "Zodzio 'yra' kiekis");
        check(kiekiai["miestas"] == 1, "Zodzio 'miestas' kiekis");
        check(kiekiai["gražus"] == 1, "Zodzio 'gražus' kiekis");
    }

    {
        std::string clean = isvalytiEilute("Labas, pasauli! Kaip sekasi?");
        check(clean.find(',') == std::string::npos, "Skyrybos zenklas ',' pasalintas");
        check(clean.find('!') == std::string::npos, "Skyrybos zenklas '!' pasalintas");
        check(clean.find('?') == std::string::npos, "Skyrybos zenklas '?' pasalintas");
        check(clean.find("labas") != std::string::npos, "Zodis 'labas' mazosiomis");
    }

    {
        std::vector<std::string> eilutes = {
            "Vilnius yra miestas. Vilnius yra gražus.",
            "Vilnius turi istoriją."
        };
        auto kiekiai = skaiciuotiZodzius(eilutes);
        auto crossRef = kurtiCrossReference(eilutes, kiekiai);
        check(crossRef["vilnius"].size() == 2, "Cross-reference 'vilnius' eiluciu skaicius");
        check(crossRef["vilnius"][0] == 1, "Cross-reference 'vilnius' pirma eilute");
        check(crossRef["vilnius"][1] == 2, "Cross-reference 'vilnius' antra eilute");
    }

    {
        std::vector<std::string> eilutes = {
            "Svetaine: https://www.vu.lt/",
            "Taip pat www.vilnius.lt ir vu.lt",
            "Dar saitas.xyz"
        };
        auto urls = rastiURL(eilutes);
        check(urls.count("https://www.vu.lt/") == 1, "URL 'https://www.vu.lt/' rastas");
        check(urls.count("www.vilnius.lt") == 1, "URL 'www.vilnius.lt' rastas");
        check(urls.count("vu.lt") == 1, "URL 'vu.lt' rastas");
        check(urls.count("saitas.xyz") == 1, "URL 'saitas.xyz' rastas");
    }

    std::cout << "\nRezultatai: " << passed << " PASS, " << failed << " FAIL\n";
    return failed == 0 ? 0 : 1;
}
