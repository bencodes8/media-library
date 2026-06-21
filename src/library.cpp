#include "library.hpp"

#include <algorithm>
#include <ostream>
#include <stdexcept>

namespace {
    std::string to_lower(const std::string& s) {
        std::string text = s;
        std::transform(text.begin(), text.end(), text.begin(),
            [](unsigned char c) { return std::tolower(c); }
        );
        return text;
    }
}

void Library::add(std::unique_ptr<MediaItem> item)
{
    m_items.push_back(std::move(item));
}
std::vector<MediaItem*> Library::search(const std::string& needle) const
{
    std::vector<MediaItem*> res{};
    const std::string s = to_lower(needle);

    for (const auto& item : m_items)
    {
        const std::string title = to_lower(item->title());
        if (title.find(s) != std::string::npos)
            res.push_back(item.get());
    }

    return res;
}
void Library::check_out(const std::string& title, int today)
{
    for (auto& item : m_items)
    {
        if (item->title() == title)
            return item->check_out(today);
    }

    throw std::invalid_argument("Title does not exist in the current library catalog\n");
}
std::int64_t Library::return_item(const std::string& title, int today)
{
    for (auto& item : m_items)
    {
        if (item->title() == title)
            return item->return_item(today);
    }

    throw std::invalid_argument("Title does not exist in the current library catalog\n");
}
void Library::print_catalog(std::ostream& os) const
{
    os << "--- Library Catalog ---\n";
    for (const auto& item : m_items)
    {
        item->print(os);
    }
}
