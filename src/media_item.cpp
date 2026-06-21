#include "media_item.hpp"

#include <algorithm>
#include <ostream>
#include <stdexcept>

MediaItem::MediaItem(std::string title)
         : m_title { std::move(title) }
{
    if (m_title.empty())
        throw std::invalid_argument("Title cannot be empty\n");
}
MediaItem::~MediaItem() = default;

void MediaItem::check_out(int today, int loan_days)
{
    if (is_checked_out())
        throw std::runtime_error("Item is already checked out\n");

    m_due_day = today + loan_days;
    m_checked_out = true;
}
std::int64_t MediaItem::return_item(int today)
{
    if (!is_checked_out())
        throw std::runtime_error("Cannot return an item that hasn't been checked out\n");

    int tmp = m_due_day;
    m_due_day = 0;
    m_checked_out = false;

    return std::max(0, today - tmp) * daily_late_fee_cents();
}
void MediaItem::print(std::ostream& os) const
{
    os << '[' << type_name() << "] - " << m_title;
    if (is_checked_out())
        os << " (Due on day: " << m_due_day << ')';
    os << '\n';
}

std::ostream& operator<<(std::ostream& os, const MediaItem& item)
{
    item.print(os);
    return os;
}
