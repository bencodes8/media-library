#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>

class MediaItem {
public:
    explicit MediaItem(std::string title);
    virtual ~MediaItem();

    void check_out(int today, int loan_days = 14);
    std::int64_t return_item(int today);
    bool is_checked_out() const { return m_checked_out; }
    const std::string& title() const { return m_title; }

    virtual std::int64_t daily_late_fee_cents() const = 0;
    virtual std::string type_name() const = 0;
    virtual void print(std::ostream& os) const;

private:
    std::string m_title;
    bool m_checked_out = false;
    int m_due_day = 0;
};

std::ostream& operator<<(std::ostream& os, const MediaItem& item);
