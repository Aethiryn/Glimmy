#pragma once

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <string_view>
#include <unordered_map>

namespace glimmy {


template <typename T>
concept HasSpelling = requires(const T& entry) {
    { entry.spelling } -> std::convertible_to<std::string_view>;
};


template <HasSpelling Info>
class SpellingIndex {
    private:
        std::unordered_map<std::string_view, const Info*> _map;
        std::size_t _maxLength = 0;
    
    public:
        
        template <std::size_t N>
        explicit SpellingIndex(const Info (&table)[N]) {
            _map.reserve(N);

            for (const Info& info : table) {
                [[maybe_unused]] const bool inserted = _map.emplace(info.spelling, &info).second;

                assert(inserted && "non-unique key in table");
                _maxLength = std::max(_maxLength, info.spelling.size());
            }
        }
        
        [[nodiscard]] const Info* find(std::string_view spelling) const noexcept {
            const auto it = _map.find(spelling);

            return it == _map.end() ? nullptr : it->second;
        }
        
        [[nodiscard]] const Info* findLongestPrefix(std::string_view text) const noexcept {
            for (std::size_t length = std::min(_maxLength, text.size()); length >= 1; length--) {
                if (const Info* info = find(text.substr(0, length))) return info;
            }
            
            return nullptr;
        }
};

}  // namespace glimmy