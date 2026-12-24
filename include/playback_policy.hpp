#pragma once

#include <cstddef>
#include <string_view>
#include <vector>

namespace music
{

class IPlaybackPolicy
{
public:
    virtual ~IPlaybackPolicy() = default;

    virtual std::vector<std::size_t> BuildOrder(std::size_t count) const = 0;
    virtual std::string_view Name() const = 0;
};

class SequentialPolicy final : public IPlaybackPolicy
{
public:
    std::vector<std::size_t> BuildOrder(std::size_t count) const override
    {
        std::vector<std::size_t> order;
        order.reserve(count);
        for (std::size_t i = 0; i < count; ++i)
        {
            order.push_back(i);
        }
        return order;
    }

    std::string_view Name() const override { return "последовательно"; }
};

class ReversePolicy final : public IPlaybackPolicy
{
public:
    std::vector<std::size_t> BuildOrder(std::size_t count) const override
    {
        std::vector<std::size_t> order;
        order.reserve(count);
        for (std::size_t i = count; i > 0; --i)
        {
            order.push_back(i - 1);
        }
        return order;
    }

    std::string_view Name() const override { return "в обратном порядке"; }
};

} // namespace music