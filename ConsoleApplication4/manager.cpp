#include "pch.h"
#include "manager.h"
#include <algorithm>
#include <memory>

void Manager::addAphorism(const std::string& content, const std::string& author, int year) {
    items.push_back(std::make_shared<Aphorism>(content, author, year));
}

void Manager::addProverb(const std::string& content, const std::string& country, int year) {
    items.push_back(std::make_shared<Proverb>(content, country, year));
}

size_t Manager::size() const {
    return items.size();
}

void Manager::removeByContent(const std::string& keyword) {
    items.erase(std::remove_if(items.begin(), items.end(),
        [&](const std::shared_ptr<Artefact>& a) {
            return a->content.find(keyword) != std::string::npos;
        }), items.end());
}

void Manager::removeByYear(int year) {
    items.erase(std::remove_if(items.begin(), items.end(),
        [&](const std::shared_ptr<Artefact>& a) {
            return a->year == year;
        }), items.end());
}

void Manager::removeByAuthor(const std::string& author) {
    items.erase(std::remove_if(items.begin(), items.end(),
        [&](const std::shared_ptr<Artefact>& a) {
            auto ap = std::dynamic_pointer_cast<Aphorism>(a);
            return ap && (ap->author.find(author) != std::string::npos);
        }), items.end());
}

void Manager::removeByCountry(const std::string& country) {
    items.erase(std::remove_if(items.begin(), items.end(),
        [&](const std::shared_ptr<Artefact>& a) {
            auto pv = std::dynamic_pointer_cast<Proverb>(a);
            return pv && (pv->country.find(country) != std::string::npos);
        }), items.end());
}

void Manager::printAll(std::ostream& os) const {
    for (auto& obj : items) {
        obj->print(os);
        os << "\n";
    }
}

void ArtefactManager::addAphorism(const std::string& content, const std::string& author, int year) {
    if (content.empty() || author.empty()) throw std::invalid_argument("Empty field");
    container.push_back(std::make_shared<Aphorism>(content, author, year));
}

void ArtefactManager::addProverb(const std::string& content, const std::string& country, int year) {
    if (content.empty() || country.empty()) throw std::invalid_argument("Empty field");
    container.push_back(std::make_shared<Proverb>(content, country, year));
}

void ArtefactManager::removeByAuthor(const std::string& author) {
    container.erase(std::remove_if(container.begin(), container.end(),
        [&](const std::shared_ptr<Artefact>& obj) {
            auto a = std::dynamic_pointer_cast<Aphorism>(obj);
            return a && a->author == author;
        }), container.end());
}

void ArtefactManager::removeByYear(int year) {
    container.erase(std::remove_if(container.begin(), container.end(),
        [&](const std::shared_ptr<Artefact>& obj) {
            return obj->year == year;
        }), container.end());
}

size_t ArtefactManager::size() const {
    return container.size();
}
