#include "TekstoAnalize.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <regex>

std::vector<std::string> nuskaitytiTeksta(const std::string& failoVardas) {
    std::vector<std::string> eilutes;
    std::ifstream in(failoVardas);
    if (!in.is_open()) {
        std::cerr << "Klaida: nepavyko atidaryti failo " << failoVardas << "\n";
        return eilutes;
    }
    std::string line;
    while (std::getline(in, line)) {
        eilutes.push_back(line);
    }
    return eilutes;
}

std::string isvalytiEilute(const std::string& eilute) {
    std::string rez = eilute;
    for (char& c : rez) {
        if (std::ispunct(static_cast<unsigned char>(c))) {
            c = ' ';
        } else {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return rez;
}

std::map<std::string, int> skaiciuotiZodzius(const std::vector<std::string>& eilutes) {
    std::map<std::string, int> zodziuKiekiai;
    for (const auto& eilute : eilutes) {
        std::string clean = isvalytiEilute(eilute);
        std::istringstream iss(clean);
        std::string word;
        while (iss >> word) {
            zodziuKiekiai[word]++;
        }
    }
    return zodziuKiekiai;
}

void isvestiZodzius(const std::map<std::string, int>& zodziuKiekiai, const std::string& failoVardas) {
    std::ofstream out(failoVardas);
    if (!out.is_open()) {
        std::cerr << "Klaida: nepavyko sukurti failo " << failoVardas << "\n";
        return;
    }
    for (const auto& [word, count] : zodziuKiekiai) {
        if (count > 1) {
            out << word << " " << count << "\n";
        }
    }
}

std::map<std::string, std::vector<int>> kurtiCrossReference(
    const std::vector<std::string>& eilutes,
    const std::map<std::string, int>& zodziuKiekiai) {
    std::map<std::string, std::vector<int>> crossRef;
    for (int i = 0; i < static_cast<int>(eilutes.size()); ++i) {
        std::string clean = isvalytiEilute(eilutes[i]);
        std::istringstream iss(clean);
        std::string word;
        while (iss >> word) {
            auto it = zodziuKiekiai.find(word);
            if (it != zodziuKiekiai.end() && it->second > 1) {
                auto& lines = crossRef[word];
                if (lines.empty() || lines.back() != i + 1) {
                    lines.push_back(i + 1);
                }
            }
        }
    }
    return crossRef;
}

void isvestiCrossReference(
    const std::map<std::string, std::vector<int>>& crossRef,
    const std::string& failoVardas) {
    std::ofstream out(failoVardas);
    if (!out.is_open()) {
        std::cerr << "Klaida: nepavyko sukurti failo " << failoVardas << "\n";
        return;
    }
    for (const auto& [word, lines] : crossRef) {
        out << word << ": ";
        for (size_t i = 0; i < lines.size(); ++i) {
            if (i) out << ", ";
            out << lines[i];
        }
        out << "\n";
    }
}

std::set<std::string> rastiURL(const std::vector<std::string>& eilutes) {
    std::set<std::string> urls;
    std::regex urlRegex(R"((https?://[^\s]+)|(www\.[^\s]+)|([a-zA-Z0-9-]+\.[a-zA-Z]{2,}(?:/[^\s]*)?))");
    for (const auto& eilute : eilutes) {
        std::string text = eilute;
        std::smatch m;
        while (std::regex_search(text, m, urlRegex)) {
            std::string url = m.str();
            while (!url.empty() && std::ispunct(static_cast<unsigned char>(url.back())) && url.back() != '/') {
                url.pop_back();
            }
            if (!url.empty()) urls.insert(url);
            text = m.suffix();
        }
    }
    return urls;
}

void isvestiURL(const std::set<std::string>& urls, const std::string& failoVardas) {
    std::ofstream out(failoVardas);
    if (!out.is_open()) {
        std::cerr << "Klaida: nepavyko sukurti failo " << failoVardas << "\n";
        return;
    }
    std::cout << "\nRasti URL adresai:\n";
    for (const auto& url : urls) {
        std::cout << "  " << url << "\n";
        out << url << "\n";
    }
}

void analizuotiTeksta(const std::string& tekstoFailas) {
    std::vector<std::string> eilutes = nuskaitytiTeksta(tekstoFailas);
    if (eilutes.empty()) return;

    auto zodziuKiekiai = skaiciuotiZodzius(eilutes);
    isvestiZodzius(zodziuKiekiai, "zodziai.txt");

    auto crossRef = kurtiCrossReference(eilutes, zodziuKiekiai);
    isvestiCrossReference(crossRef, "cross_reference.txt");

    auto urls = rastiURL(eilutes);
    isvestiURL(urls, "urls.txt");

    std::cout << "\nTeksto analize baigta.\n";
    std::cout << "Zodziu failas: zodziai.txt\n";
    std::cout << "Cross-reference failas: cross_reference.txt\n";
    std::cout << "URL failas: urls.txt\n";
}
