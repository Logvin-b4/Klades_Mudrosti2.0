#include "pch.h"
#include "artefact.h"

Artefact::Artefact(const std::string& c, int y) : content(c), year(y) {}
void Artefact::print(std::ostream& os) const { os << content << " | " << year; }
Artefact::~Artefact() = default;

Aphorism::Aphorism(const std::string& c, const std::string& a, int y)
    : Artefact(c, y), author(a) {}
void Aphorism::print(std::ostream& os) const {
    os << "Афоризм | Автор: " << author << " | " << content << " | " << year;
}

Proverb::Proverb(const std::string& c, const std::string& ctr, int y)
    : Artefact(c, y), country(ctr) {}
void Proverb::print(std::ostream& os) const {
    os << "Пословица | Страна: " << country << " | " << content << " | " << year;
}
