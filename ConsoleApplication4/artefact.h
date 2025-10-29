#pragma once
#include <string>
#include <iostream>

class Artefact {
public:
    std::string content;
    int year;

    Artefact(const std::string& c, int y);
    virtual void print(std::ostream& os) const;
    virtual ~Artefact();
};

class Aphorism : public Artefact {
public:
    std::string author;
    Aphorism(const std::string& c, const std::string& a, int y);
    void print(std::ostream& os) const override;
};

class Proverb : public Artefact {
public:
    std::string country;
    Proverb(const std::string& c, const std::string& ctr, int y);
    void print(std::ostream& os) const override;
};
