#include "items.hpp"

#include <ostream>
#include <stdexcept>

Book::Book(std::string title, std::string author, int pages)
    : MediaItem{std::move(title)}, m_author{std::move(author)}, m_pages{pages}
{

}
std::int64_t Book::daily_late_fee_cents() const
{
    return 50;
}
std::string Book::type_name() const
{
    return "Book";
}
void Book::print(std::ostream& os) const
{
    MediaItem::print(os);
    os << "  Author: " << m_author << '\n';
    os << "  Pages: " << m_pages << '\n';
}

Audiobook::Audiobook(std::string title, std::string narrator, int minutes)
    : MediaItem{std::move(title)}, m_narrator{std::move(narrator)}, m_minutes{minutes}
{

}
std::int64_t Audiobook::daily_late_fee_cents() const
{
    return 100;
}
std::string Audiobook::type_name() const
{
    return "Audiobook";
}
void Audiobook::print(std::ostream& os) const
{
    MediaItem::print(os);
    os << "  Narrator: " << m_narrator << '\n';
    os << "  Total Minutes: " << m_minutes << '\n';
}

Film::Film(std::string title, std::string director, int minutes)
    : MediaItem{std::move(title)}, m_director{std::move(director)}, m_minutes{minutes}
{

}
std::int64_t Film::daily_late_fee_cents() const
{
    return 200;
}
std::string Film::type_name() const
{
    return "Film";
}
void Film::print(std::ostream& os) const {
    MediaItem::print(os);
    os << "  Director: " << m_director << '\n';
    os << "  Total Minutes: " << m_minutes << '\n';
}
