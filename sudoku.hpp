#pragma once
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace sudoku {
    json check(const json& board);
    json hint(const json& board, const json& solution);
}