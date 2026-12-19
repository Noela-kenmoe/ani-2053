#include <cstdint>
#include <iostream>

namespace {

constexpr std::uint64_t kMibBytes = 1048576ULL;
constexpr std::uint64_t kHalfMibBytes = 524288ULL; // 1 048 576 / 2

void PrintMibRounded(std::uint64_t bytes) {
    // Arrondi au centième le plus proche, moitié exacte vers le haut :
    // round(bytes * 100 / 1048576) = (bytes * 100 + 524288) / 1048576
    const unsigned __int128 scaled =
        static_cast<unsigned __int128>(bytes) * 100ULL + kHalfMibBytes;
    const std::uint64_t hundredths = static_cast<std::uint64_t>(scaled / kMibBytes);

    const std::uint64_t whole = hundredths / 100ULL;
    const std::uint64_t frac = hundredths % 100ULL;

    std::cout << whole << '.';
    if (frac < 10ULL) {
        std::cout << '0';
    }
    std::cout << frac;
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t itemSize = 0;
    std::uint64_t depth = 0;
    std::uint64_t budget = 0;
    if (!(std::cin >> itemSize >> depth >> budget)) {
        return 0;
    }

    const std::uint64_t perElement = itemSize * depth;

    std::uint64_t boardsCount = 0;
    std::uint64_t n = 0;
    while (std::cin >> n) {
        const unsigned __int128 cost128 =
            static_cast<unsigned __int128>(perElement) * static_cast<unsigned __int128>(n);
        const std::uint64_t cost = static_cast<std::uint64_t>(cost128);

        const char* verdict = (cost128 <= static_cast<unsigned __int128>(budget))
                                  ? "INSTANTANE"
                                  : "INVERSE";

        std::cout << n << " COUT " << cost << " MIO ";
        PrintMibRounded(cost);
        std::cout << " VERDICT " << verdict << '\n';

        ++boardsCount;
    }

    const std::uint64_t threshold = (perElement == 0ULL) ? 0ULL : (budget / perElement);

    std::cout << "PLANCHES " << boardsCount << '\n';
    std::cout << "PAR_ELEMENT " << perElement << '\n';
    std::cout << "SEUIL " << threshold << '\n';

    return 0;
}
