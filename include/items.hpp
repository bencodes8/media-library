#pragma once

#include "media_item.hpp"

class Book final : public MediaItem {
public:
    Book(std::string title, std::string author, int pages);
    std::int64_t daily_late_fee_cents() const override;
    std::string type_name() const override;
    void print(std::ostream& os) const override;
private:
    std::string m_author;
    int m_pages = 0;
};

class Audiobook : public MediaItem {
public:
    Audiobook(std::string title, std::string narrator, int minutes);
    std::int64_t daily_late_fee_cents() const override;
    std::string type_name() const override;
    void print(std::ostream& os) const override;
private:
    std::string m_narrator;
    int m_minutes = 0;
};

class Film : public MediaItem {
public:
    Film(std::string title, std::string director, int minutes);
    std::int64_t daily_late_fee_cents() const override;
    std::string type_name() const override;
    void print(std::ostream& os) const override;
private:
    std::string m_director;
    int m_minutes = 0;
};
