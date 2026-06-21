#pragma once

#include <memory>
#include <string>
#include <vector>

#include "media_item.hpp"

class Library {
public:
    void add(std::unique_ptr<MediaItem> item);
    std::vector<MediaItem*> search(const std::string& needle) const;
    void check_out(const std::string& title, int today);
    std::int64_t return_item(const std::string& title, int today);
    void print_catalog(std::ostream& os) const;

private:
    std::vector<std::unique_ptr<MediaItem>> m_items;
};
