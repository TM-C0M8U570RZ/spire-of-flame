#ifndef SOFHELPERS_H
#define SOFHELPERS_H

#include <concepts>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <QPixmap>
#include <QImage>
#include <QColor>

template<class T>
concept IsNumber = std::integral<T> || std::floating_point<T>;

class SofHelpers
{
public:
    SofHelpers();
    static std::string toHexString(IsNumber auto num)
    {
        using T = decltype(num);
        if constexpr(std::integral<T>)
        {
            std::ostringstream oss;
            oss << std::setfill('0') << std::hex;
            oss << std::setw(sizeof(num) * 2) << static_cast<uint64_t>(num);
            return oss.str();
        }
        else if constexpr(std::same_as<T, float>)
        {
            uint32_t hexRep = *reinterpret_cast<uint32_t*>(&num);
            std::ostringstream oss;
            oss << std::setfill('0') << std::hex;
            oss << std::setw(sizeof(hexRep) * 2) << hexRep;
            return oss.str();
        }
        else if constexpr(std::same_as<T, double>)
        {
            uint64_t hexRep = *reinterpret_cast<uint64_t*>(&num);
            std::ostringstream oss;
            oss << std::setfill('0') << std::hex;
            oss << std::setw(sizeof(hexRep) * 2) << hexRep;
            return oss.str();
        }
    }

    static void floodFill(QPixmap& pm, int x, int y, const QColor& replacement);

private:
    static inline int row[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static inline int col[] = {-1, 0, 1, -1, 1, -1, 0, 1};
};

#endif // SOFHELPERS_H
