#pragma once

namespace shelfsense {

// Money is always stored as whole paise (1 rupee = 100 paise).
// Never use float or double for money: they cannot store values like 0.1 exactly.
using Paise = long long;

inline Paise rupees_to_paise(long long rupees) {
    return rupees * 100;
}

}  // namespace shelfsense
