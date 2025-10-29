#pragma once
#include "artefact.h"
#include <vector>
#include <memory>
#include <string>

class Manager {
    std::vector<std::shared_ptr<Artefact>> items;
public:
    void addAphorism(const std::string& content, const std::string& author, int year);
    void addProverb(const std::string& content, const std::string& country, int year);
    size_t size() const;

    void removeByContent(const std::string& keyword);
    void removeByYear(int year);
    void removeByAuthor(const std::string& author);
    void removeByCountry(const std::string& country);

    void printAll(std::ostream& os) const;
};
class ArtefactManager {
    std::vector<std::shared_ptr<Artefact>> container;
public:
    void addAphorism(const std::string& content, const std::string& author, int year);
    void addProverb(const std::string& content, const std::string& country, int year);
    void removeByAuthor(const std::string& author);
    void removeByYear(int year);
    size_t size() const;
};

