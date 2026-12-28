/**
 * @file TekstoAnalize.h
 * @brief Teksto analizės funkcijos: žodžių skaičiavimas, cross-reference, URL paieška.
 */

#ifndef TEKSTO_ANALIZE_H
#define TEKSTO_ANALIZE_H

#include <string>
#include <vector>
#include <map>
#include <set>

/**
 * @brief Nuskaito tekstą iš failo į eilučių vektorių.
 * @param failoVardas Failo pavadinimas
 * @return Eilučių vektorius
 */
std::vector<std::string> nuskaitytiTeksta(const std::string& failoVardas);

/**
 * @brief Išvalo eilutę nuo skyrybos ženklų ir grąžina mažąsias raides.
 * @param eilute Pradinė eilutė
 * @return Išvalyta eilutė
 */
std::string isvalytiEilute(const std::string& eilute);

/**
 * @brief Suskaičiuoja kiekvieno žodžio pasikartojimus.
 * @param eilutes Teksto eilutės
 * @return Žodžių kiekiai (raktas – žodis, reikšmė – kiekis)
 */
std::map<std::string, int> skaiciuotiZodzius(const std::vector<std::string>& eilutes);

/**
 * @brief Išveda žodžius, pasikartojusius >1 kartą, į failą.
 * @param zodziuKiekiai Žodžių kiekiai
 * @param failoVardas Išvesties failas
 */
void isvestiZodzius(const std::map<std::string, int>& zodziuKiekiai, const std::string& failoVardas);

/**
 * @brief Sukuria cross-reference lentelę: žodis → eilutės, kuriose jis pasirodė.
 * @param eilutes Teksto eilutės
 * @param zodziuKiekiai Žodžių kiekiai
 * @return Map'as žodis → eilučių numeriai
 */
std::map<std::string, std::vector<int>> kurtiCrossReference(
    const std::vector<std::string>& eilutes,
    const std::map<std::string, int>& zodziuKiekiai);

/**
 * @brief Išveda cross-reference lentelę į failą.
 * @param crossRef Cross-reference duomenys
 * @param failoVardas Išvesties failas
 */
void isvestiCrossReference(
    const std::map<std::string, std::vector<int>>& crossRef,
    const std::string& failoVardas);

/**
 * @brief Randa URL adresus tekste (pilnus ir sutrumpintus).
 * @param eilutes Teksto eilutės
 * @return Unikalūs URL adresai
 */
std::set<std::string> rastiURL(const std::vector<std::string>& eilutes);

/**
 * @brief Išveda URL adresus į failą ir ekraną.
 * @param urls URL adresai
 * @param failoVardas Išvesties failas
 */
void isvestiURL(const std::set<std::string>& urls, const std::string& failoVardas);

/**
 * @brief Atlieka visą teksto analizę: skaičiavimą, cross-reference, URL paiešką.
 * @param tekstoFailas Teksto failas
 */
void analizuotiTeksta(const std::string& tekstoFailas);

#endif
